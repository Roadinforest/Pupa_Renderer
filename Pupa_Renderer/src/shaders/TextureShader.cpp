#include "TextureShader.h"

bool TextureShader::vertex(const Vertex& in_vertex, int vertex_index, vec4f& out_clip_pos) {
    assert(p_DrawUniforms && "DrawUniforms pointer is null!");

    // 1. 通过指针访问 Uniform 数据进行MVP变换
    out_clip_pos = p_DrawUniforms->mvp * embed<4>(in_vertex.position, 1.f);

    // 2. 准备 Varying 数据
    vec3f world_normal = proj<3>(p_DrawUniforms->modelMatrix_inv_T * embed<4>(in_vertex.normal, 0.f));

    // 将变换后的法线存入 varying_normal
    varying_normal.set_col(vertex_index, world_normal); 
    // 存储UV坐标
    varying_uv.set_col(vertex_index, in_vertex.texcoord);

    return true;
}

bool TextureShader::fragment(const vec3f& barycentric, TGAColor& out_color) {
    assert(p_FrameUniforms && p_DrawUniforms && "Uniforms pointers are null!");
    
    // 1. 插值 Varying 数据
    vec3f interpolated_normal = normalized(varying_normal * barycentric);
    vec2f interpolated_uv = varying_uv * barycentric;

    // 2. 纹理采样
    const Model* model = p_DrawUniforms->model;
    if (!model) { /* 错误处理 */ return false; }
    TGAColor texture_color = model->diffuse().get(
        model->diffuse().get_width() * interpolated_uv.x,
        model->diffuse().get_height() * interpolated_uv.y
    );
    
    // 3. 计算光照强度
    float intensity = std::max(0.f, interpolated_normal * p_FrameUniforms->lightDir);
    intensity = 0.7;

    // 4. 混合光照和纹理颜色
    out_color = texture_color * intensity;

    return true;
}