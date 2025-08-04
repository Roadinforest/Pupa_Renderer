#include "TextureShader.h"

//bool TextureShader::vertex(const Vertex& in_vertex, int vertex_index, vec4f& out_clip_pos) {
//    assert(p_DrawUniforms && "DrawUniforms pointer is null!");
//
//    // 1. 通过指针访问 Uniform 数据进行MVP变换
//    out_clip_pos = p_DrawUniforms->mvp * embed<4>(in_vertex.position, 1.f);
//
//    // 2. 准备 Varying 数据
//    vec3f world_normal = proj<3>(p_DrawUniforms->modelMatrix_inv_T * embed<4>(in_vertex.normal, 0.f));
//
//    // 将变换后的法线存入 varying_normal
//    varying_normal.set_col(vertex_index, world_normal); 
//    // 存储UV坐标
//    varying_uv.set_col(vertex_index, in_vertex.texcoord);
//
//    return true;
//}
//
//bool TextureShader::fragment(const vec3f& barycentric, TGAColor& out_color) {
//    assert(p_FrameUniforms && p_DrawUniforms && "Uniforms pointers are null!");
//
//
//	// 1. 插值 Varying 数据
//	vec3f interpolated_normal = normalized(varying_normal * barycentric);
//
//	static int count = 0;
//
//	if (norm(interpolated_normal) < 1e-3) { // 用平方长度避免开方，效率更高
//		
//		printf("%d vertex too small", count++);
//		return false; // 丢弃这个片段 (discard)
//	}
//
//	vec2f interpolated_uv = varying_uv * barycentric;
//
//	// 2. 纹理采样
//	const Model* model = p_DrawUniforms->model;
//	if (!model) { return false; }
//	TGAColor texture_color = model->diffuse().get(
//		model->diffuse().get_width() * interpolated_uv.x,
//		model->diffuse().get_height() * interpolated_uv.y
//	);
//
//	// 3. 计算光照强度
//	float intensity = std::max(0.5f, interpolated_normal * p_FrameUniforms->lightDir);
//	//intensity = 0.7;
//
//	// 4. 混合光照和纹理颜色
//	out_color = texture_color * intensity;
//
//	return true;
//}


bool TextureShader::vertex(const Vertex& in_vertex, int vertex_index, vec4f& out_clip_pos) {
    // 1. MVP 变换 (保持不变)
    out_clip_pos = p_DrawUniforms->mvp * embed<4>(in_vertex.position, 1.f);

    // 2. 准备新的 Varying 数据
    mat4 viewModelMatrix = p_FrameUniforms->viewMatrix * p_DrawUniforms->modelMatrix;
    mat4 normalMatrix = viewModelMatrix.invert_transpose(); // 真正的法线矩阵

    // a) 变换位置到观察空间
    vec3f view_pos = proj<3>(viewModelMatrix * embed<4>(in_vertex.position, 1.f));
    varying_view_pos.set_col(vertex_index, view_pos);

    // b) 变换法线到观察空间
    vec3f view_normal = normalized(proj<3>(normalMatrix * embed<4>(in_vertex.normal, 0.f)));
    varying_view_normal.set_col(vertex_index, view_normal);
    
    // c) 传递 UV
    varying_uv.set_col(vertex_index, in_vertex.texcoord);

    return true;
}

bool TextureShader::fragment(const vec3f& barycentric, TGAColor& out_color) {
    // 1. 插值 Varying (现在得到的是观察空间的数据)
    vec3f interpolated_view_normal = normalized(varying_view_normal * barycentric);
    vec2f interpolated_uv = varying_uv * barycentric;
    
    // 2. 将光照方向也变换到观察空间
    // 这个变换其实可以在 vertex shader 中做一次然后作为 varying 传递，效率更高
    // 但为了清晰，我们先在这里做
    vec3f light_dir_view = normalized(proj<3>(p_FrameUniforms->viewMatrix * embed<4>(p_FrameUniforms->lightDir, 0.f)));

    // 3. 在观察空间中进行光照计算
    float intensity = std::max(0.f, interpolated_view_normal * light_dir_view);

    // 4. 纹理采样
	const Model* model = p_DrawUniforms->model;
	if (!model) { return false; }
	TGAColor texture_color = model->diffuse().get(
		model->diffuse().get_width() * interpolated_uv.x,
		model->diffuse().get_height() * interpolated_uv.y
	);
    
    // 5. 混合
    out_color = texture_color * intensity;

    return true;
}