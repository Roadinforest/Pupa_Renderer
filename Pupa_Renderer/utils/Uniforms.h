#pragma once
#include "utils/geometry.h"
#include "utils/tgaimage.h"
#include "utils/Model.h"

// Per-Frame Uniforms: 每一帧设置一次
struct FrameUniforms {
    mat4 viewMatrix=mat4::identity();
    mat4 projectionMatrix=mat4::identity();
    vec3f lightDir;
    //vec3f cameraPos;
};

// Per-Draw Uniforms: 每次调用 DrawModel 时设置一次
struct DrawUniforms {
    mat4 modelMatrix=mat4::identity();
    mat4 mvp=mat4::identity();
    mat4 modelMatrix_inv_T=mat4::identity();
    const Model* model = nullptr; // 指向当前绘制的模型，用于纹理采样
};
