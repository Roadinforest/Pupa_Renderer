#pragma once
#include "IShader.h"


class NormalShader : public IShader
{
private:
	// --- Varyings ---
	mat<3, 3, float> varying_view_pos;   // 存储3个顶点的观察空间位置
	mat<3, 3, float> varying_view_normal; // 存储3个顶点的观察空间法线

public:
	bool vertex(const Vertex& in_vertex, int vertex_index, vec4f& out_clip_pos) override;
	bool fragment(const vec3f& barycentric, TGAColor& out_color) override;
};

