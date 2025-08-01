#pragma once
#include "IShader.h"
#include "utils/geometry.h"

class FlatShader : public IShader {
public:
    // --- Uniforms ---
    TGAColor uniform_BaseColor;

public:
    bool vertex(const Vertex& in_vertex, int vertex_index , vec4f& out_clip_pos)override;
    bool fragment(const vec3f& barycentric, TGAColor& out_color)override ;

private:
    vec3f varying_world_pos[3];
};