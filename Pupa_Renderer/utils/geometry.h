#pragma once
#include <cmath>
#include <cassert>
#include <iostream>
#include <initializer_list>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// --- vec 泛型定义 ---
template<int n, typename T> struct vec {
	T data[n] = {}; // 使用 {} 进行值初始化，对所有类型都安全

	T& operator[](const int i) { assert(i >= 0 && i < n); return data[i]; }
	const T& operator[](const int i) const { assert(i >= 0 && i < n); return data[i]; }

	vec() = default; // 添加默认构造函数
	vec(std::initializer_list<T> list) {
		assert(list.size() == n && "Initializer list size must match vector dimension!");
		int i = 0;
		for (const T& val : list) {
			data[i++] = val;
		}
	}
};

// --- vec 运算符重载 ---

template<int n, typename T> T operator*(const vec<n, T>& lhs, const vec<n, T>& rhs) {
	T ret = T(0);
	for (int i = n; i--; ret += lhs[i] * rhs[i]);
	return ret;
}

template<int n, typename T> vec<n, T> operator+(const vec<n, T>& lhs, const vec<n, T>& rhs) {
	vec<n, T> ret = lhs;
	for (int i = n; i--; ret[i] += rhs[i]);
	return ret;
}

template<int n, typename T> vec<n, T> operator-(const vec<n, T>& lhs, const vec<n, T>& rhs) {
	vec<n, T> ret = lhs;
	for (int i = n; i--; ret[i] -= rhs[i]);
	return ret;
}

template<int n, typename T> vec<n, T> operator*(const vec<n, T>& lhs, const T& rhs) {
	vec<n, T> ret = lhs;
	for (int i = n; i--; ret[i] *= rhs);
	return ret;
}

template<int n, typename T> vec<n, T> operator*(const T& lhs, const vec<n, T>& rhs) {
	return rhs * lhs;
}

template<int n, typename T> vec<n, T> operator/(const vec<n, T>& lhs, const T& rhs) {
	vec<n, T> ret = lhs;
	for (int i = n; i--; ret[i] /= rhs);
	return ret;
}

template<int n, typename T> std::ostream& operator<<(std::ostream& out, const vec<n, T>& v) {
	out << "(";
	for (int i = 0; i < n - 1; i++) out << v[i] << ",";
	out << v[n - 1] << ")";
	return out;
}

// --- vec 特化版本 ---

template<typename T> struct vec<2, T> {
	T x = 0, y = 0;
	vec() = default;
	vec(T x, T y) : x(x), y(y) {}
	T& operator[](const int i) { assert(i >= 0 && i < 2); return i ? y : x; }
	const T& operator[](const int i) const { assert(i >= 0 && i < 2); return i ? y : x; }
};

template<typename T> struct vec<3, T> {
	T x = 0, y = 0, z = 0;
	vec() = default;
	vec(T x, T y, T z) : x(x), y(y), z(z) {}
	T& operator[](const int i) { assert(i >= 0 && i < 3); return i ? (1 == i ? y : z) : x; }
	const T& operator[](const int i) const { assert(i >= 0 && i < 3); return i ? (1 == i ? y : z) : x; }
};

template<typename T> struct vec<4, T> {
	T x = 0, y = 0, z = 0, w = 0;
	vec() = default;
	vec(T x, T y, T z, T w) : x(x), y(y), z(z), w(w) {}
	T& operator[](const int i) { assert(i >= 0 && i < 4); return i < 2 ? (i ? y : x) : (2 == i ? z : w); }
	const T& operator[](const int i) const { assert(i >= 0 && i < 4); return i < 2 ? (i ? y : x) : (2 == i ? z : w); }
	vec<2, T> xy()  const { return { x, y }; }
	vec<3, T> xyz() const { return { x, y, z }; }
};

template<int N>
vec<N, float> float_cast(const vec<N, int>& _vec)
{
	vec<N, float> vec_f;
	for (int i = 0; i < N; ++i) {
		vec_f[i] = static_cast<float>(_vec[i]);
	}
	return vec_f;
}

template<int N>
vec<N, int> int_cast(const vec<N, float>& _vec)
{
	vec<n, int> vec_f;
	for (int i = 0; i < N; ++i) {
		vec_f[i] = static_cast<int>(_vec[i]+0.5);
	}
	return vec_f;
}

// --- 类型别名 ---

using vec2f = vec<2, float>;
using vec3f = vec<3, float>;
using vec4f = vec<4, float>;
using vec2i = vec<2, int>;
using vec3i = vec<3, int>;
using vec4i = vec<4, int>;


// --- 实用函数 ---

template<int n, typename T> T norm_squared(const vec<n, T>& v) {
	return v * v;
}

template<int n, typename T> float norm(const vec<n, T>& v) {
	return std::sqrt(norm_squared(v));
}

template<int n, typename T> vec<n, float> normalized(const vec<n, T>& v) {
	// Normalization almost always implies a float result
	return vec<n, float>(v) / norm(v);
}

template<typename T> vec<3, T> cross(const vec<3, T>& v1, const vec<3, T>& v2) {
	return { v1.y * v2.z - v1.z * v2.y, v1.z * v2.x - v1.x * v2.z, v1.x * v2.y - v1.y * v2.x };
}
// Cross product operator using ^ symbol
template<typename T> vec<3, T> operator^(const vec<3, T>& lhs, const vec<3, T>& rhs) {
	return cross(lhs, rhs);
}


// --- mat 泛型定义 ---
template<int n, typename T> struct dt;

template<int nrows, int ncols, typename T> struct mat {
	vec<ncols, T> rows[nrows] = {};

	vec<ncols, T>& operator[](const int idx) { assert(idx >= 0 && idx < nrows); return rows[idx]; }
	const vec<ncols, T>& operator[](const int idx) const { assert(idx >= 0 && idx < nrows); return rows[idx]; }
	
	mat() = default;

	template<typename... Args>
	mat(Args... args) {
		static_assert(sizeof...(args) == nrows * ncols, "Incorrect number of arguments for matrix initialization");

		T values[] = { static_cast<T>(args)... };

		for (int i = 0; i < nrows; ++i) {
			for (int j = 0; j < ncols; ++j) {
				rows[i][j] = values[i * ncols + j];
			}
		}
	}

	T det() const {
		return dt<ncols, T>::det(*this);
	}

	T cofactor(const int row, const int col) const {
		mat<nrows - 1, ncols - 1, T> submatrix;
		for (int i = 0; i < nrows - 1; i++)
			for (int j = 0; j < ncols - 1; j++)
				submatrix[i][j] = rows[i < row ? i : i + 1][j < col ? j : j + 1];
		return submatrix.det() * ((row + col) % 2 ? T(-1) : T(1));
	}

	mat<nrows, ncols, T> invert_transpose() const {
		mat<nrows, ncols, T> adjugate;
		for (int i = 0; i < nrows; i++)
			for (int j = 0; j < ncols; j++)
				adjugate[i][j] = cofactor(j, i); // Adjugate is the transpose of the cofactor matrix
		return adjugate;
	}

	mat<nrows, ncols, T> invert() const {
		mat<nrows, ncols, T> adj = invert_transpose().transpose();
		T determinant = T(0);
		for (int i = 0; i < ncols; ++i) {
			determinant += rows[0][i] * adj[i][0];
		}
		return adj / determinant;
	}

	mat<ncols, nrows, T> transpose() const {
		mat<ncols, nrows, T> ret;
		for (int i = 0; i < ncols; i++)
			for (int j = 0; j < nrows; j++)
				ret[i][j] = rows[j][i];
		return ret;
	}

	static mat<ncols, nrows, T> identity() {
		assert(ncols == nrows);
		mat<ncols, ncols, T> ret;
		for (int i = 0; i < ncols; i++)
			ret[i][i] = 1;
		return ret;
	}

};

using mat4 = mat<4, 4, float>;
using mat3 = mat<3, 3, float>;


// --- mat 运算符重载 ---

template<int nrows, int ncols, typename T> vec<nrows, T> operator*(const mat<nrows, ncols, T>& lhs, const vec<ncols, T>& rhs) {
	vec<nrows, T> ret;
	for (int i = 0; i < nrows; i++) {
		ret[i] = lhs[i] * rhs;
	}
	return ret;
}

template<int R1, int C1, int C2, typename T> mat<R1, C2, T> operator*(const mat<R1, C1, T>& lhs, const mat<C1, C2, T>& rhs) {
	mat<R1, C2, T> result;
	for (int i = 0; i < R1; i++) {
		for (int j = 0; j < C2; j++) {
			for (int k = 0; k < C1; k++) {
				result[i][j] += lhs[i][k] * rhs[k][j];
			}
		}
	}
	return result;
}

template<int nrows, int ncols, typename T> mat<nrows, ncols, T> operator/(const mat<nrows, ncols, T>& lhs, const T& val) {
	mat<nrows, ncols, T> result;
	for (int i = 0; i < nrows; i++) result[i] = lhs[i] / val;
	return result;
}

template<int nrows, int ncols, typename T> std::ostream& operator<<(std::ostream& out, const mat<nrows, ncols, T>& m) {
	for (int i = 0; i < nrows; i++) out << m[i] << std::endl;
	return out;
}

// --- 行列式模板元编程 ---
template<int n, typename T> struct dt {
	static T det(const mat<n, n, T>& src) {
		T ret = 0;
		for (int i = 0; i < n; i++) ret += src[0][i] * src.cofactor(0, i);
		return ret;
	}
};

template<typename T> struct dt<1, T> {
	static T det(const mat<1, 1, T>& src) {
		return src[0][0];
	}
};


// --- 维度转换辅助函数 (Embedding and Projection) ---

/**
 * @brief "Embeds" a vector into a higher dimension.
 * @tparam dest_dim The dimension of the output vector.
 * @tparam src_dim The dimension of the input vector.
 * @tparam T The data type of the vectors.
 * @param v The input vector to be embedded.
 * @param fill The value to fill the new dimensions with. Defaults to 1.
 * @return A new vector of dimension 'dest_dim'.
 */
template<int dest_dim, int src_dim, typename T>
inline vec<dest_dim, T> embed(const vec<src_dim, T>& v, T fill = 1) {
	// 确保目标维度高于或等于源维度
	static_assert(dest_dim >= src_dim, "Embedding destination dimension must be >= source dimension.");

	vec<dest_dim, T> ret;
	for (int i = 0; i < src_dim; i++) {
		ret[i] = v[i];
	}
	for (int i = src_dim; i < dest_dim; i++) {
		ret[i] = fill;
	}
	return ret;
}


/**
 * @brief "Projects" a vector to a lower dimension by dropping components.
 * @tparam dest_dim The dimension of the output vector.
 * @tparam src_dim The dimension of the input vector.
 * @tparam T The data type of the vectors.
 * @param v The input vector to be projected.
 * @return A new vector of dimension 'dest_dim'.
 */
template<int dest_dim, int src_dim, typename T>
inline vec<dest_dim, T> proj(const vec<src_dim, T>& v) {
	// 确保目标维度低于或等于源维度
	static_assert(dest_dim <= src_dim, "Projection destination dimension must be <= source dimension.");

	vec<dest_dim, T> ret;
	for (int i = 0; i < dest_dim; i++) {
		ret[i] = v[i];
	}
	return ret;
}

// For Transform.h
namespace transform {

	inline mat4 scale(const vec3f& s) {
		mat4 m = mat4::identity();
		m[0][0] = s.x;
		m[1][1] = s.y;
		m[2][2] = s.z;
		return m;
	}

	inline 	mat4 translate(const vec3f& t) {
		mat4 m = mat4::identity();
		m[0][3] = t.x;
		m[1][3] = t.y;
		m[2][3] = t.z;
		return m;
	}

	inline mat4 orthographic(float l, float r, float b, float t, float n, float f)
	{
		mat4 translate = mat4::identity();
		translate[0][3] = -(r + l) / 2.0f;
		translate[1][3] = -(t + b) / 2.0f;
		translate[2][3] = -(n + f) / 2.0f;

		mat4 scale = mat4::identity();
		scale[0][0] = 2.0f / (r - l);
		scale[1][1] = 2.0f / (t - b);
		scale[2][2] = 2.0f / (n - f);

		return scale * translate;
	}
	    inline mat4 perspective_standard(float fov_deg, float aspect, float near_plane, float far_plane) {
        // 断言确保输入参数有效
        assert(aspect > 0.0f);
        assert(far_plane > near_plane);
        assert(near_plane > 0.0f);

        mat4 Result; // 默认是零矩阵

        // 将角度转换为弧度
        const float fov_rad = fov_deg * static_cast<float>(M_PI) / 180.0f;
        const float tan_half_fov = std::tan(fov_rad / 2.0f);

        // --- 矩阵元素的计算 ---
        
        // [0][0]: X轴缩放
        // aspect * tan_half_fov 是近平面宽度的一半
        Result[0][0] = 1.0f / (aspect * tan_half_fov);

        // [1][1]: Y轴缩放
        // tan_half_fov 是近平面高度的一半
        Result[1][1] = 1.0f / (tan_half_fov);
        
        // [2][2]: 用于映射 Z 坐标
        Result[2][2] = - (far_plane + near_plane) / (far_plane - near_plane);
        
        // [2][3]: 用于映射 Z 坐标
        Result[2][3] = - (2.0f * far_plane * near_plane) / (far_plane - near_plane);

        // [3][2]: 将观察空间的 Z 值存入 W 分量，用于透视除法
        Result[3][2] = -1.0f;
        
        // [3][3] 保持为 0，因为 W_clip = -Z_view

        return Result;
    }

	inline 	mat4 perspective(float fov_deg, float aspect, float near, float far) {
		// 1. 构建“挤压”矩阵 (Perspective-to-Orthographic)
		mat4 persp_to_ortho; 
		persp_to_ortho[0][0] = near;
		persp_to_ortho[1][1] = near;
		persp_to_ortho[2][2] = near + far;
		persp_to_ortho[2][3] = -near * far;
		persp_to_ortho[3][2] = -1.0f; 

		// 2. 计算正交投影所需的边界
		float fov_rad = fov_deg * M_PI / 180.0;
		float top = std::tan(fov_rad / 2.0f) * near;
		float bottom = -top;
		float right = top * aspect;
		float left = -right;

		// 3. 构建正交投影矩阵
		mat4 ortho = orthographic(left, right, bottom, top, near, far);

		// 4. 组合得到最终的透视投影矩阵
		return ortho * persp_to_ortho;
	}
}
