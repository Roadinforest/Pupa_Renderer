#pragma once

#include "utils/geometry.h" 

struct Vertex
{
    vec3f position; // 顶点在模型空间中的位置 (x, y, z)
    vec3f normal;   // 顶点法线，描述表面朝向，用于计算光照
    vec2f texcoord; // 纹理坐标 (UV)，用于从2D纹理图片上采样颜色
    TGAColor color;    // 顶点的颜色 (RGBA)，可以用于简单的颜色插值

    float one_over_w;

    // --- 高级光照属性 (用于法线贴图等高级技术) ---
    // vec3f tangent;   // 切线，用于切线空间法线贴图
    // vec3f bitangent; // 副切线 (或叫双切线)

    Vertex(const vec3f& pos = vec3f{}, const vec3f& norm = vec3f{}, const vec2f& uv = vec2f{}, const TGAColor& col = White)
        : position(pos), normal(norm), texcoord(uv), color(col) {}
};
