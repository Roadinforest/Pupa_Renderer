#pragma once
#include "IShader.h"

class TextureShader : public IShader {
private:
    // --- Varyings ---
    mat<2, 3, float> varying_uv;
    mat<3, 3, float> varying_normal;

public:
    virtual bool vertex(const Vertex& in_vertex, int vertex_index, vec4f& out_clip_pos) override;
    virtual bool fragment(const vec3f& barycentric, TGAColor& out_color) override;
};