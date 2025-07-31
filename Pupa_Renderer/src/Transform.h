#pragma once
#include "utils/geometry.h"
#include "utils/quaternion.h" 

class Transform {
private:
    vec3f t_Position;
    quat  t_Rotation;
    vec3f t_Scale;

public:
    Transform() 
        : t_Position({0,0,0}), t_Rotation(), t_Scale({1,1,1}) {}

    mat4 get_model_matrix() const {
        // SRT: Scale -> Rotate -> Translate
        mat4 scale_mat = transform::scale(t_Scale); 
        mat4 rot_mat   = t_Rotation.to_rotation_matrix();
        mat4 trans_mat = transform::translate(t_Position);
        return trans_mat * rot_mat * scale_mat;
    }

    Transform& set_position(const vec3f& pos) { t_Position = pos; return *this; }
    Transform& set_scale(const vec3f& scl) { t_Scale = scl; return *this; }
    Transform& set_rotation(const quat& rot) { t_Rotation = rot; return *this; }
    Transform& set_rotation_euler(const vec3f& euler_rad) {
        t_Rotation = quat::from_euler_angles(euler_rad);
        return *this;
    }
    
    Transform& scale(const vec3f& scl) { t_Scale = scl; return *this; }
    Transform& translate(const vec3f& delta) { t_Position = t_Position + delta; return *this; }
    Transform& rotate(const vec3f& axis, float angle_rad) {
        t_Rotation = quat::from_axis_angle(normalized(axis), angle_rad) * t_Rotation;
        return *this;
    }
};