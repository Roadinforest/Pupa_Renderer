// Camera.h
#pragma once
#include "utils/geometry.h"
#include "Transform.h"

enum class ProjectionType {
    Perspective,        // 透视投影
    Orthographic        // 正交投影
};

class Camera {
public:
	vec3f position{ 0,0,0 };
	ProjectionType projection_type = ProjectionType::Perspective;

	float fov_degrees = 45.0f;  // 度数 
	float aspect_ratio = 1.0f;
	float near_plane = 0.1f;
	float far_plane = 100.0f;

	float ortho_size = 2.0f; // Top - Buttom 



public:
	vec3f target{ 0,0,0 };
	vec3f world_up{ 0,1,0 };

	Camera(vec3f _position) :position(_position) {}

	mat4 get_projection_matrix() const {
		mat4 per = transform::perspective(fov_degrees, aspect_ratio, near_plane, far_plane);
		float half_height = ortho_size * 0.5f;
		float half_width = half_height * aspect_ratio;
		mat4 ortho = transform::orthographic(-half_width, half_width, -half_height, half_height, near_plane, far_plane);

		if (projection_type == ProjectionType::Perspective) {
			return transform::perspective(fov_degrees, aspect_ratio, near_plane, far_plane);
		}
		else {
			float half_height = ortho_size * 0.5f;
			float half_width = half_height * aspect_ratio;
			return transform::orthographic(-half_width, half_width, -half_height, half_height, near_plane, far_plane);
		}
	}

	void look_at(const vec3f& _target, const vec3f& _world_up = { 0, 1, 0 }) {
		target = _target;
		world_up = _world_up;
	}

	mat4 get_view_matrix() const{
		vec3f forward = normalized(position - target);
		vec3f right = normalized(world_up ^ forward);
		vec3f up = normalized(forward ^ right);

		mat4 translate = mat4::identity();
		translate[0][3] = -position.x;
		translate[1][3] = -position.y;
		translate[2][3] = -position.z;
		translate[3][3] = 1;

		mat4 rotate = mat4::identity();
		rotate[0] = embed<4, 3, float>(right, 0);
		rotate[1] = embed<4, 3, float>(up, 0);
		rotate[2] = embed<4, 3, float>(forward, 0);
		rotate[3][3] = 1;
		rotate = rotate.transpose();

		return rotate * translate;
	}

	void set_project_type(ProjectionType type) {
		projection_type = type;
	}
};