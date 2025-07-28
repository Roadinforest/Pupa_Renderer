#pragma once

#include "utils/tgaimage.h"
#include "utils/shape.h" 
#include "utils/Model.h" 

#define DRAWMETHOD DrawType::Bbox   //画三角形方式

struct TGAColor;

enum class DrawType
{
    Bbox = 0, Scan = 1
};

class Renderer2D
{
public:
    explicit Renderer2D(TGAImage& target);
    ~Renderer2D();

    void DrawLine(int x0, int y0, int x1, int y1, const TGAColor& color);
    void DrawLine(const vec2f& v0, const vec2f& v1, const TGAColor& color);
    
    void DrawTriangleFrame(const triangle2Df& tri, const TGAColor& color);
    void DrawModel(const char* objFilePath);

	template<DrawType t>
	void DrawTriangle(const triangle3Df& tri, const TGAColor& color)
	{
		if constexpr (t == DrawType::Bbox)
		{
			DrawTriangleBbox(tri, color);
		}
		else if constexpr (t == DrawType::Scan)
		{
			DrawTriangleScan(tri, color);
		}
	}

	template<DrawType t>
	void DrawTriangle(const triangle2Df*& tri, const TGAColor*& color)
	{
		if constexpr (t == DrawType::Bbox)
		{
			DrawTriangleBbox(tri, color);
		}
		else if constexpr (t == DrawType::Scan)
		{
			DrawTriangleScan(tri, color);
		}
	}


	template<DrawType t>
	void DrawTriangle(const triangle3Df& tri,const TGAColor* ver_color,const vec3f* nor)
	{
		if constexpr (t == DrawType::Bbox)
		{
			DrawTriangleBbox(tri, ver_color, nor);
		}
		else if constexpr (t == DrawType::Scan)
		{
			DrawTriangleScan(tri, ver_color, nor);
		}
	}

private:
	// 2D Draw Triangle
	void DrawTriangleBbox(const triangle2Df & tri, const TGAColor & color);
	void DrawTriangleScan(const triangle2Df & tri, const TGAColor & color);

	// 3D Draw Triangle
	void DrawTriangleBbox(const triangle3Df & tri, const TGAColor & color);
	void DrawTriangleScan(const triangle3Df & tri, const TGAColor & color);

	// 3D Texture
	void DrawTriangleBbox(const triangle3Df & tri, const TGAColor * ver_color, const vec3f * nor);
	void DrawTriangleScan(const triangle3Df & tri, const TGAColor * ver_color, const vec3f * nor);

	Bbox GetBbox(const triangle2Df & tri, const TGAImage & image);

	template<int n>
	vec3f Barycentric(const vec<n, float>&P, const triangle<vec<n, float>>&tri)
	{
		const auto& [A, B, C] = tri.vertices;

		// 构建用于叉乘的两个向量
		// 第一个向量是 (AC_x, AB_x, PA_x)
		// 第二个向量是 (AC_y, AB_y, PA_y)
		// 无论输入是2D还是3D，我们只关心它们的前两个维度(x, y)来计算叉乘的z分量
		vec3f s0 = { C.x - A.x, B.x - A.x, A.x - P.x };
		vec3f s1 = { C.y - A.y, B.y - A.y, A.y - P.y };

		// 执行叉乘
		vec3f u = s0 ^ s1;

		// 检查三角形是否退化 (面积接近于0)
		// u.z 在几何上与三角形 ABC 面积的两倍成正比(计算后得到)
		if (std::abs(u.z) < 1e-5) {
			return { -1.f, 1.f, 1.f };
		}

		return {
			1.f - (u.x + u.y) / u.z,
			u.y / u.z,
			u.x / u.z
		};
	}

	bool InsideTri(const vec2i & point, const triangle2Df & tri);

	// 将obj中坐标x，y（-1,+1）转化为image的坐标，z不变
	inline vec3f world2screen(vec3f v) {
		return vec3f(int((v.x + 1.) * width / 2. + .5), int((v.y + 1.) * height / 2. + .5), v.z);
	}

private:
	TGAImage& m_Target;
	int width, height;
	float* z_Buffer;
	vec3f light_dir;
};
