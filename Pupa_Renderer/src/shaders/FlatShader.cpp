#include "FlatShader.h"
bool FlatShader::vertex(const Vertex& in_vertex, int vertex_index, vec4f& out_clip_pos) {
    // 坐标变换——齐次坐标系
    out_clip_pos = p_DrawUniforms->mvp * embed<4>(in_vertex.position, 1.f);
    // 将顶点的世界坐标存储起来，为 fragment 阶段计算平面法线做准备
    varying_world_pos[vertex_index] = proj<3>(p_DrawUniforms->modelMatrix* embed<4>(in_vertex.position, 1.f));
    
    return true;
}

bool FlatShader::fragment(const vec3f& barycentric, TGAColor& out_color) {
    (void)barycentric; // 平面着色，依然忽略重心坐标

    // 1. 在片段处理阶段，计算平面法线
    vec3f face_normal = normalized(cross(varying_world_pos[1] - varying_world_pos[0], varying_world_pos[2] - varying_world_pos[0]));
    // 2. 计算光照强度
    float intensity = std::max(0.f, face_normal * p_FrameUniforms->lightDir);
    //intensity = 0.8f;
    // 3. 计算最终颜色
    out_color = uniform_BaseColor * intensity;

    return true;
}
