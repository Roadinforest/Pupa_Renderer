#include "NormalShader.h"

bool NormalShader::vertex(const Vertex& in_vertex, int vertex_index, vec4f& out_clip_pos) {

    static int count = 0;
    vec3f model_normal = in_vertex.normal;
    
    // 1. MVP 变换 
    out_clip_pos = p_DrawUniforms->mvp * embed<4>(in_vertex.position, 1.f);

    // 2. 准备新的 Varying 数据
    mat4 viewModelMatrix = p_FrameUniforms->viewMatrix * p_DrawUniforms->modelMatrix;
    mat4 normalMatrix = viewModelMatrix.invert_transpose(); 

    // a) 变换位置到观察空间
    vec3f view_pos = proj<3>(viewModelMatrix * embed<4>(in_vertex.position, 1.f));
    varying_view_pos.set_col(vertex_index, view_pos);

    // b) 变换法线到观察空间
    vec3f view_normal = normalized(proj<3>(normalMatrix * embed<4>(in_vertex.normal, 0.f)));
    varying_view_normal.set_col(vertex_index, view_normal);

    return true;
}

bool NormalShader::fragment(const vec3f& barycentric, TGAColor& out_color) {
    vec3f interpolated_view_normal = normalized(varying_view_normal * barycentric);

	// 将 [-1, 1] 范围的法线分量映射到 [0, 1] 范围
	float R = (interpolated_view_normal.x + 1.0f) / 2.0f * 255.0f;
	float G = (interpolated_view_normal.y + 1.0f) / 2.0f * 255.0f;
	float B = (interpolated_view_normal.z + 1.0f) / 2.0f * 255.0f;

	out_color = TGAColor(R, G, B, 0);

	return true;
}
