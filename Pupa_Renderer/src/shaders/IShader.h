#pragma once

#include "utils/TGAImage.h"
#include "utils/shape.h"
#include "utils/uniforms.h"
#include "utils/geometry.h"

class IShader {
public:
    virtual ~IShader() = default;

    // 顶点着色器：接收模型空间顶点，输出齐次裁剪空间坐标
    // 返回值 `true` 表示顶点应该被保留，`false` 表示被裁剪
	// vertex shader 接收更多上下文信息
    // in_vertex: 当前处理的原始模型顶点
    // vertex_index: 当前顶点是三角形的第几个顶点 (0, 1, or 2)
    // out_clip_pos: 输出的齐次裁剪坐标
    virtual bool vertex(const Vertex& in_vertex, int vertex_index , vec4f& out_clip_pos) = 0;

    // 片段着色器：接收重心坐标，输出最终颜色
    // 返回值 `true` 表示像素应该被绘制，`false` 表示被丢弃 
    virtual bool fragment(const vec3f& barycentric, TGAColor& out_color) = 0;

    const FrameUniforms* p_FrameUniforms = nullptr;
    const DrawUniforms* p_DrawUniforms = nullptr;
};;

