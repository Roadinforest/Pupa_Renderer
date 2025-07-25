#include "Renderer2D.h"
#include <cmath> 
#include <algorithm> 

Renderer2D::Renderer2D(TGAImage& target)
	: m_Target(target)
{
	width = target.get_width();
	height = target.get_height();

	z_Buffer = new float[width*height];

	// 记得全部初始化为负无穷
	float negative_flt_max = -std::numeric_limits<float>::max();
	std::fill(z_Buffer, z_Buffer + (width * height), negative_flt_max);
}

Renderer2D::~Renderer2D()
{
	delete z_Buffer;
}

// 使用 Bresenham 算法画线
void Renderer2D::DrawLine(int x0, int y0, int x1, int y1, const TGAColor& color) {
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
			m_Target.set(y, x, color);
		}
		else {
			m_Target.set(x, y, color);
		}
		error2 += derror2;
		if (error2 > dx) {
			y += (y1 > y0 ? 1 : -1);
			error2 -= dx * 2;
		}
	}
}

void Renderer2D::DrawLine(const vec2f& v0, const vec2f& v1, const TGAColor& color)
{
	DrawLine(v0.x, v0.y, v1.x, v1.y, color);
}

void Renderer2D::DrawTriangleFrame(const triangle2Df& tri, const TGAColor& color)
{
	DrawLine(tri[0], tri[1], color);
	DrawLine(tri[1], tri[2], color);
	DrawLine(tri[2], tri[0], color);
}

void Renderer2D::DrawModel(const char* objFilePath)
{
	Model* model = new Model(objFilePath);

	vec3f light_dir{ 0,0,-1 };

	for (int i = 0; i < model->nfaces(); i++) {
		vec3f screen_coords[3];
		vec3f world_coords[3];
		for (int j = 0; j < 3; j++) {
			vec3f v = model->vert(i, j);
			screen_coords[j] = world2screen(v);
			world_coords[j] = v;
		}
		vec3f n = (world_coords[2] - world_coords[0]) ^ (world_coords[1] - world_coords[0]);
		n = normalized<3, float>(n);

		float intensity = n * light_dir;
		if (intensity > 0) {
			triangle tri{ screen_coords[0], screen_coords[1], screen_coords[2] };
			DrawTriangle<DRAWMETHOD>(tri, TGAColor(intensity * 255, intensity * 255, intensity * 255, 255));
		}
	}
	delete model;
}

void Renderer2D::DrawTriangleScan(const triangle2Df& tri, const TGAColor& color)
{
	vec2f v0 = tri[0], v1 = tri[1], v2 = tri[2];
	if (v0.y > v1.y) std::swap(v0, v1);
	if (v0.y > v2.y) std::swap(v0, v2);
	if (v1.y > v2.y) std::swap(v1, v2);

	int total_height = v2.y - v0.y;
	if (total_height == 0) return;

	int height1 = v1.y - v0.y;
	if (height1 > 0) {
		float slope_long = (v2.x - v0.x) / total_height;
		float slope_short = (v1.x - v0.x) / height1;
		float x_long = v0.x;
		float x_short = v0.x;
		for (int y = v0.y; y < v1.y; y++) {
			DrawLine(x_long + 0.5f, y, x_short + 0.5f, y, color);
			x_long += slope_long;
			x_short += slope_short;
		}
	}

	int height2 = v2.y - v1.y;
	if (height2 > 0) {
		float slope_long = (v2.x - v0.x) / total_height;
		float slope_short = (v2.x - v1.x) / height2;
		float x_long = v0.x + height1 * slope_long;
		float x_short = v1.x;
		for (int y = v1.y; y <= v2.y; y++) {
			DrawLine(x_long + 0.5f, y, x_short + 0.5f, y, color);
			x_long += slope_long;
			x_short += slope_short;
		}
	}
}

void Renderer2D::DrawTriangleScan(const triangle3Df& _tri, const TGAColor& color)
{
	triangle2Df tri = drop_z(_tri);
	vec2f v0 = tri[0], v1 = tri[1], v2 = tri[2];
	if (v0.y > v1.y) std::swap(v0, v1);
	if (v0.y > v2.y) std::swap(v0, v2);
	if (v1.y > v2.y) std::swap(v1, v2);

	int total_height = v2.y - v0.y;
	if (total_height == 0) return;

	int height1 = v1.y - v0.y;
	if (height1 > 0) {
		float slope_long = (v2.x - v0.x) / total_height;
		float slope_short = (v1.x - v0.x) / height1;
		float x_long = v0.x;
		float x_short = v0.x;
		for (int y = v0.y; y < v1.y; y++) {
			DrawLine(x_long + 0.5f, y, x_short + 0.5f, y, color);
			x_long += slope_long;
			x_short += slope_short;
		}
	}

	int height2 = v2.y - v1.y;
	if (height2 > 0) {
		float slope_long = (v2.x - v0.x) / total_height;
		float slope_short = (v2.x - v1.x) / height2;
		float x_long = v0.x + height1 * slope_long;
		float x_short = v1.x;
		for (int y = v1.y; y <= v2.y; y++) {
			DrawLine(x_long + 0.5f, y, x_short + 0.5f, y, color);
			x_long += slope_long;
			x_short += slope_short;
		}
	}
}
void Renderer2D::DrawTriangleBbox(const triangle2Df& tri, const TGAColor& color)
{
	Bbox bbox = GetBbox(tri, m_Target);
	for (int x = bbox.minVec.x; x <= bbox.maxVec.x; x++) {
		for (int y = bbox.minVec.y; y <= bbox.maxVec.y; y++) {
			if (InsideTri({ x, y }, tri)) {
				m_Target.set(x, y, color);
			}
		}
	}
}

void Renderer2D::DrawTriangleBbox(const triangle3Df& tri, const TGAColor& color)
{
	triangle2Df _tri = drop_z(tri);
	Bbox bbox = GetBbox(_tri, m_Target);

	for (int x = bbox.minVec.x; x <= bbox.maxVec.x; x++) {
		for (int y = bbox.minVec.y; y <= bbox.maxVec.y; y++) {
			vec3f P{ (float)x,(float)y,0.0f };
            vec3f bc_screen  = Barycentric(P,tri);
            if (bc_screen.x<0 || bc_screen.y<0 || bc_screen.z<0) continue;
            P.z = 0;
            for (int i=0; i<3; i++) P.z += tri.vertices[i].z*bc_screen[i]; //通过重心坐标得到z
            if (z_Buffer[int(P.x+P.y*width)]<P.z) {
                z_Buffer[int(P.x+P.y*width)] = P.z;
                m_Target.set(P.x, P.y, color);
            }
		}
	}
}


// --- 内部辅助函数实现 ---

Bbox Renderer2D::GetBbox(const triangle2Df& tri, const TGAImage& image)
{
	vec2f minVec{ (float)(width - 1), (float)(height- 1) };
	vec2f maxVec{ 0, 0 };
	for (int i = 0; i < TRI_DIM; i++) {
		minVec.x = std::max(0.0f, std::min(minVec.x, tri.vertices[i].x));
		maxVec.x = std::min((float)(width- 1), std::max(maxVec.x, tri.vertices[i].x));
		minVec.y = std::max(0.0f, std::min(minVec.y, tri.vertices[i].y));
		maxVec.y = std::min((float)(height - 1), std::max(maxVec.y, tri.vertices[i].y));
	}
	return { minVec, maxVec };
}

bool Renderer2D::InsideTri(const vec2i& point, const triangle2Df& tri)
{
	vec3f bc_screen = Barycentric(float_cast(point),tri);
	return bc_screen.x >= 0 && bc_screen.y >= 0 && bc_screen.z >= 0;
}
