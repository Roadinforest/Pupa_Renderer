#pragma once
#include "utils/tgaimage.h"
#include "utils/geometry.h"
#include <limits>

#define TRI_DIM 3
#define FLOAT_MAX std::numeric_limits<float>::max()
#define FLOAT_MIN std::numeric_limits<float>::min()

enum class DrawType
{
	Scan = 0, Bbox = 1
};

struct triangle
{
    vec2 vertices[TRI_DIM];
	triangle(std::initializer_list<vec2> list) {
		assert(list.size() == TRI_DIM && "Initializer list size must match triangle dimension!");
		int i = 0;
		for (vec<2> val : list) {
			vertices[i++] = val;
		}
	}

	vec2& operator[](const int i) { assert(i >= 0 && i < TRI_DIM); return vertices[i]; }
	vec2  operator[](const int i) const { assert(i >= 0 && i < TRI_DIM); return vertices[i]; }
};

namespace Shape
{
	void DrawLine(int x0, int y0, int x1, int y1, TGAImage& image, TGAColor color);

	void DrawTriangleFrame(vec2 v0,vec2 v1,vec2 v2, TGAImage &image,TGAColor color);

	void DrawTriangleScan(triangle tri, TGAImage& image, TGAColor color);
	void DrawTriangleBbox(triangle tri, TGAImage& image, TGAColor color);

	void DrawTriangleFrame(const triangle& tri, TGAImage& image, TGAColor color);

	template<DrawType t>
	void DrawTriangle(triangle tri, TGAImage& image, TGAColor color)
	{
		if (t == DrawType::Bbox)
		{
			DrawTriangleBbox(tri, image, color);
		}
		else if (t == DrawType::Scan)
		{
			DrawTriangleScan(tri, image, color);
		}
	}


}
