#pragma once

#include "geometry.h" 
#include <cmath>

struct quat {
    // 数据成员：(x, y, z) 代表虚部 (向量部分), w 代表实部 (标量部分)
    float x, y, z, w;

    // --- 构造函数 ---

    // 默认构造函数：创建一个单位四元数 (无旋转)
    quat() : x(0.f), y(0.f), z(0.f), w(1.f) {}

    quat(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    /**
     * @brief 从旋转轴和旋转角创建四元数。
     * @param axis 旋转轴 (必须是单位向量)。
     * @param angle_rad 旋转角度 (弧度)。
     * @return 代表该旋转的四元数。
     */
    static quat from_axis_angle(const vec3f& axis, float angle_rad) {
        float half_angle = angle_rad * 0.5f;
        float s = std::sin(half_angle);
        return quat(
            axis.x * s,
            axis.y * s,
            axis.z * s,
            std::cos(half_angle)
        );
    }

    /**
     * @brief 从欧拉角 (弧度) 创建四元数。
     * @param euler_angles_rad 一个 vec3f，其中 x, y, z 分别代表 Pitch, Yaw, Roll。
     * @param order 旋转顺序，默认为 "YXZ" (Yaw -> Pitch -> Roll)，这是常见的顺序，偏航（Yaw）、俯仰（Pitch）和滚转（Roll）
     * @return 代表该旋转的四元数。
     * @attention 本质上还是使用欧拉角，所以没有办法避免万向死锁问题。
     */
    static quat from_euler_angles(const vec3f& euler_angles_rad) {
        float cy = std::cos(euler_angles_rad.y * 0.5f); // Yaw
        float sy = std::sin(euler_angles_rad.y * 0.5f);
        float cp = std::cos(euler_angles_rad.x * 0.5f); // Pitch
        float sp = std::sin(euler_angles_rad.x * 0.5f);
        float cr = std::cos(euler_angles_rad.z * 0.5f); // Roll
        float sr = std::sin(euler_angles_rad.z * 0.5f);

        return quat(
            cr * sp * cy - sr * cp * sy,
            cr * cp * sy + sr * sp * cy,
            sr * cp * cy - cr * sp * sy,
            cr * cp * cy + sr * sp * sy
        );
    }
    

	void normalize() {
		float mag = std::sqrt(x * x + y * y + z * z + w * w);
		if (mag > 0.0f) {
			x /= mag; y /= mag; z /= mag; w /= mag;
		}
		else { // 非法四元数
			throw std::runtime_error("Attempted to normalize a zero-length quaternion.");
		}
	}

	quat normalized() const {
		quat q = *this;
		q.normalize();
		return q;
	}

	/**
	 * @brief 计算共轭四元数。对于单位四元数，其共轭等于其逆。
	 * @return 共轭四元数。
	 */
	quat conjugate() const {
		return quat(-x, -y, -z, w);
	}

	/**
	 * @brief 将四元数转换为 4x4 旋转矩阵。
	 * @return 代表相同旋转的 mat4。
	 */
	mat4 to_rotation_matrix() const {
		// 确保是单位四元数以获得正确的旋转矩阵
		quat q = this->normalized();

		float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
		float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
		float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;

		mat4 m = mat4::identity();
		m[0][0] = 1.f - 2.f * (yy + zz); m[0][1] = 2.f * (xy - wz);     m[0][2] = 2.f * (xz + wy);
		m[1][0] = 2.f * (xy + wz);     m[1][1] = 1.f - 2.f * (xx + zz); m[1][2] = 2.f * (yz - wx);
		m[2][0] = 2.f * (xz - wy);     m[2][1] = 2.f * (yz + wx);     m[2][2] = 1.f - 2.f * (xx + yy);

		return m;
	}
};

/**
 * @brief 四元数乘法，用于组合旋转。
 * @note 旋转应用的顺序是从右到左，即 q_total = q_new * q_old。
 */
inline quat operator*(const quat& q1, const quat& q2) {
	return quat(
		q1.w * q2.x + q1.x * q2.w + q1.y * q2.z - q1.z * q2.y,
		q1.w * q2.y - q1.x * q2.z + q1.y * q2.w + q1.z * q2.x,
		q1.w * q2.z + q1.x * q2.y - q1.y * q2.x + q1.z * q2.w,
		q1.w * q2.w - q1.x * q2.x - q1.y * q2.y - q1.z * q2.z
	);
}

/**
 * @brief 用四元数旋转一个向量。
 */
inline vec3f operator*(const quat& q, const vec3f& v) {
	// v' = q * v * q^-1
	// 对于单位四元数，q^-1 = q.conjugate()
	// 优化的计算方法如下：
	vec3f q_vec = { q.x, q.y, q.z };
	vec3f uv = cross(q_vec, v);
	vec3f uuv = cross(q_vec, uv);
	return v + (uv * 2.f * q.w) + (uuv * 2.f);
}

// --- 球面线性插值 (Slerp) ---

/**
 * @brief 在两个四元数之间进行球面线性插值。
 * @param a 起始旋转。
 * @param b 结束旋转。
 * @param t 插值因子，范围 [0, 1]。
 * @return 插值后的旋转四元数。
 */
inline quat slerp(quat a, quat b, float t) {
	float dot = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;

	// 如果点积为负，反转其中一个四元数以走最短路径
	if (dot < 0.0f) {
		b = quat(-b.x, -b.y, -b.z, -b.w);
		dot = -dot;
	}

	const float DOT_THRESHOLD = 0.9995f;
	if (dot > DOT_THRESHOLD) {
		// 如果角度非常小，直接使用线性插值，然后归一化
		quat result = quat(
			a.x + t * (b.x - a.x),
			a.y + t * (b.y - a.y),
			a.z + t * (b.z - a.z),
			a.w + t * (b.w - a.w)
		);
		result.normalize();
		return result;
	}

	float theta_0 = std::acos(dot);
	float theta = theta_0 * t;
	float sin_theta = std::sin(theta);
	float sin_theta_0 = std::sin(theta_0);

	float s0 = std::cos(theta) - dot * sin_theta / sin_theta_0;
	float s1 = sin_theta / sin_theta_0;

	return quat(
		(a.x * s0) + (b.x * s1),
		(a.y * s0) + (b.y * s1),
		(a.z * s0) + (b.z * s1),
		(a.w * s0) + (b.w * s1)
	);
}