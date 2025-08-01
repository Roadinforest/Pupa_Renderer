#pragma once

#include "utils/tgaimage.h"
#include "utils/shape.h" 
#include "utils/Model.h" 
#include "utils/geometry.h" 
#include "utils/uniforms.h" 

class IShader; 

class Renderer
{
public:
    explicit Renderer(TGAImage& target);
    ~Renderer();

    // --- 状态设置 API ---
    void SetViewProjectionMatrix(const mat4& view, const mat4& projection);
    void SetLightDirection(const vec3f& lightDir);
    void ClearZBuffer();

    // --- 绘图 API ---

    // 3D 绘制
    // 接收模型和其在世界空间中的变换矩阵
    /**
     * @brief 绘制模型
     * @param modelMatrix 一般由transform.get_model_matrix()得到
     */
    void DrawModel(const Model& model, const mat4& modelMatrix, IShader& shader);
    
    // 2D 绘制
    void DrawLine(int x0, int y0, int x1, int y1, const TGAColor& color);
    void DrawLine(const vec2f& v0, const vec2f& v1, const TGAColor& color);
    void DrawTriangleFrame(const triangle2Df& tri, const TGAColor& color);

private:
    TGAImage& m_Target;
    int m_Width, m_Height;
    float* m_ZBuffer;
    FrameUniforms m_FrameUniforms; // 管理每帧的 Uniforms

    // 三角形绘制的最终入口，接收屏幕空间的顶点和着色器
    void RasterizeTriangle(const Vertex& v0, const Vertex& v1, const Vertex& v2, IShader& shader);
    void RasterizeTriangle_without_w_correct(const Vertex& v0, const Vertex& v1, const Vertex& v2, IShader& shader);

    Bbox GetBbox(const triangle2Df& tri);
    
    // 将齐次裁剪空间坐标转换为屏幕坐标
    static vec3f clip_to_screen(const vec4f& clip_coords, int width, int height);

	template<int n>
	vec3f Barycentric(const vec<n, float>& P, const triangle<vec<n, float>>& tri)
	{
		const auto& [A, B, C] = tri.vertices;

		// 构建用于叉乘的两个向量
		// 第一个向量是 (AC_x, AB_x, PA_x)
		// 第二个向量是 (AC_y, AB_y, PA_y)
		// 无论输入是2D还是3D，我们只关心它们的前两个维度(x, y)来计算叉乘的z分量
		vec3f s0 = { C.x - A.x, B.x - A.x, A.x - P.x };
		vec3f s1 = { C.y - A.y, B.y - A.y, A.y - P.y };

		vec3f u = s0 ^ s1;

		// 检查三角形是否退化 (面积接近于0)
		// u.z 在几何上与三角形 ABC 面积的两倍成正比(计算后得到)
		if (std::abs(u.z) < 1e-5) {
			return { -1.f, 1.f, 1.f };
		}

        vec3f result = {
            1.f - (u.x + u.y) / u.z,
            u.y / u.z,
            u.x / u.z
        };

        return normalized(result);
	}

    // 背面剔除
    bool BackfaceCulling(const Vertex* screen_space_verts);
};

