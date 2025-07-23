#include "Shapes.h"
#include <assert.h>

struct Bbox
{
	vec2 minVec;
	vec2 maxVec;
};

namespace Shape
{
	/* 详细分析见本人博客 https://blog.csdn.net/2301_79273066/article/details/146386642?fromshare=blogdetail&sharetype=blogdetail&sharerId=146386642&sharerefer=PC&sharesource=2301_79273066&sharefrom=from_link*/
	void DrawLine(int x0, int y0, int x1, int y1, TGAImage& image, TGAColor color) {
		bool steep = false;
		if (std::abs(x0 - x1) < std::abs(y0 - y1)) {
			std::swap(x0, y0);
			std::swap(x1, y1);
			steep = true;
		}
		if (x0 > x1) {
			std::swap(x0, x1);
			std::swap(y0, y1);
		}

		int dx = x1 - x0;
		int dy = y1 - y0;
		int derror2 = std::abs(dy) * 2;
		int error2 = 0;
		int y = y0;
		for (int x = x0; x <= x1; x++) {
			if (steep) {
				image.set(y, x, color);
			}
			else {
				image.set(x, y, color);
			}
			error2 += derror2;
			if (error2 > dx) {
				y += (y1 > y0 ? 1 : -1);
				error2 -= dx * 2;
			}
		}
	}

	void DrawTriangleFrame(vec2 v0, vec2 v1, vec2 v2, TGAImage& image, TGAColor color)
	{
		DrawLine(v0.x, v0.y, v1.x, v1.y, image, color);
		DrawLine(v1.x, v1.y, v2.x, v2.y, image, color);
		DrawLine(v2.x, v2.y, v0.x, v0.y, image, color);
	}

	void DrawTriangleScan(triangle tri, TGAImage& image, TGAColor color)
	{
		auto [v0, v1, v2] = tri.vertices;

		// Lower to Upper: v0,v1,v2
		if (v0.y > v1.y) std::swap(v0, v1);
		if (v0.y > v2.y) std::swap(v0, v2);
		if (v1.y > v2.y) std::swap(v1, v2);

		int total_height = v2.y - v0.y;
		if (total_height == 0) return; // 避免除以零

		// Part 1 Lower Part
		int height1 = v1.y - v0.y;
		if (height1 > 0) {
			float slope_long_edge = (v2.x - v0.x) / total_height;
			float slope_short_edge = (v1.x - v0.x) / height1;
			float x_long = v0.x;
			float x_short = v0.x;
			for (int y = v0.y; y <= v1.y; y++) {
				DrawLine(x_long + 0.5f,y, x_short + 0.5f, y, image, color);
				x_long += slope_long_edge;
				x_short += slope_short_edge;
			}
		}

		// Part 2 Upper Part
		int height2 = v2.y - v1.y;
		if (height2 > 0) {
			float slope_long_edge = (v2.x - v0.x) / total_height;
			float slope_short_edge = (v2.x - v1.x) / height2;
			float x_long = v0.x + (v1.y - v0.y) * slope_long_edge;
			float x_short = v1.x;
			for (int y = v1.y; y <= v2.y; y++) {
				DrawLine(x_long + 0.5f,y, x_short + 0.5f, y, image, color);
				x_long += slope_long_edge;
				x_short += slope_short_edge;
			}
		}
	}

	vec3 Barycentric(vec2 P, const triangle& tri) {
		const vec2* pts = tri.vertices;
		vec3 u = vec3{ pts[2][0] - pts[0][0], pts[1][0] - pts[0][0], pts[0][0] - P[0] } ^ vec3{ pts[2][1] - pts[0][1], pts[1][1] - pts[0][1], pts[0][1] - P[1] };
		if (std::abs(u.z) < 1) return vec3{ -1.0f, 1.0f, 1.0f };
		return vec3{ 1.f - (u.x + u.y) / u.z, u.y / u.z, u.x / u.z };
	}

	vec3 Barycentric(vec2 P, vec2* pts) {
		vec3 u = vec3{ pts[2][0] - pts[0][0], pts[1][0] - pts[0][0], pts[0][0] - P[0] } ^ vec3{ pts[2][1] - pts[0][1], pts[1][1] - pts[0][1], pts[0][1] - P[1] };
		if (std::abs(u.z) < 1) return vec3{ -1.0f, 1.0f, 1.0f };
		return vec3{ 1.f - (u.x + u.y) / u.z, u.y / u.z, u.x / u.z };
	}

	Bbox GetBbox(const triangle& tri,const TGAImage& image)
	{
		vec2 minVec{ image.get_width()-1,  image.get_height()-1 }, maxVec{0,0};
		for (int i = 0; i < TRI_DIM; i++)
		{
			minVec.x = std::min(minVec.x, tri.vertices[i].x);
			maxVec.x = std::max(maxVec.x, tri.vertices[i].x);

			minVec.y = std::min(minVec.y, tri.vertices[i].y);
			maxVec.y = std::max(maxVec.y, tri.vertices[i].y);
		}
		return { minVec,maxVec };
	}

	bool InsideTri(vec2 point, triangle tri)
	{
		vec3 bc_screen = Barycentric(point, tri);
		if (bc_screen.x < 0 || bc_screen.y < 0 || bc_screen.z < 0) return false;
		return true;
	}

	void DrawTriangleBbox(triangle tri, TGAImage& image, TGAColor color)
	{
		auto [minVec, maxVec] = GetBbox(tri,image);
		std::cout << minVec << std::endl;
		std::cout << maxVec << std::endl;
		for (int x = minVec.x; x <= maxVec.x; x++)
		{
			for (int y = minVec.y; y <= maxVec.y; y++)
			{
				vec2 point{ x,y };
				if (InsideTri(point, tri))
				{
					image.set(x, y, color);
				}
			}
		}
	}

	void DrawTriangleFrame(const triangle& tri, TGAImage& image, TGAColor color)
	{
		DrawLine(tri[0].x, tri[0].y, tri[1].x, tri[1].y, image, color);
		DrawLine(tri[1].x, tri[1].y, tri[2].x, tri[2].y, image, color);
		DrawLine(tri[2].x, tri[2].y, tri[0].x, tri[0].y, image, color);
	}


}
