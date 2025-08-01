#include "Renderer.h"
#include "shaders/FlatShader.h"
#include "shaders/TextureShader.h"
#include <stdexcept>

Renderer::Renderer(TGAImage& target):m_Target(target)
{
	m_Width = target.get_width();
	m_Height = target.get_height();
	m_FrameUniforms.lightDir= { 0,0,1 };

	// 记得全部初始化为正无穷
	m_ZBuffer= new float[m_Width * m_Height];
	ClearZBuffer();
}

Renderer::~Renderer()
{
	delete m_ZBuffer;
}

void Renderer::SetViewProjectionMatrix(const mat4& view, const mat4& projection)
{
	m_FrameUniforms.viewMatrix = view;
	m_FrameUniforms.projectionMatrix = projection;
}


void Renderer::SetLightDirection(const vec3f& lightDir)
{
	m_FrameUniforms.lightDir = normalized(lightDir);
}

void Renderer::ClearZBuffer()
{
	constexpr float flt_max = std::numeric_limits<float>::max();
	std::fill(m_ZBuffer, m_ZBuffer + (m_Width * m_Height), flt_max);
}

void Renderer::DrawModel(const Model& model, const mat4& modelMatrix, IShader& shader)
{
	DrawUniforms drawUniforms;
	drawUniforms.modelMatrix = modelMatrix;   // 需要单独进行传递一个model matrix
	drawUniforms.mvp = m_FrameUniforms.projectionMatrix * m_FrameUniforms.viewMatrix * modelMatrix;
	drawUniforms.modelMatrix_inv_T = modelMatrix.invert_transpose();
	drawUniforms.model = &model;

	// Shader 绑定
	shader.p_FrameUniforms = &m_FrameUniforms;
	shader.p_DrawUniforms = &drawUniforms;

	static float _vertex_min = 10000.0f;
	static float _vertex_max = -10000.0f;
	static float _clip_min = 10000.0f;
	static float _clip_max = -10000.0f;
	static float _screen_min = 10000.0f;
	static float _screen_max = -10000.0f;

	for (int i = 0; i < model.nfaces(); i++) {
		Vertex vertices[3];

		for (int j = 0; j < 3; j++) {
			vertices[j] = model.loadVertex(i, j);
		}

		// 用于存储经过clip_to_screen处理后的顶点
		Vertex screen_space_verts[3];
		bool triangle_is_visible = true;
		for (int j = 0; j < 3; j++)
		{
			vec4f clip_pos; // 用于接收输出的齐次裁剪空间坐标
			if (!shader.vertex(vertices[j], j, clip_pos)) {
				triangle_is_visible = false;
				break;
			}
			screen_space_verts[j].position = clip_to_screen(clip_pos, m_Width, m_Height);
			screen_space_verts[j].one_over_w = 1.0f / clip_pos.w;   // 用于透视矫正

			_vertex_min = std::min(vertices[j].position.z, _vertex_min);
			_vertex_max = std::max(vertices[j].position.z, _vertex_max);
			_clip_min = std::min(clip_pos.z, _clip_min);
			_clip_max = std::max(clip_pos.z, _clip_max);
			_screen_min = std::min(screen_space_verts[j].position.z, _screen_min);
			_screen_max= std::max(screen_space_verts[j].position.z, _screen_max);
		}

		// 如果三角形被裁剪或背面剔除，则跳过
		//if (!triangle_is_visible || BackfaceCulling(screen_space_verts)) {
		//	continue;
		//}

		RasterizeTriangle(
			screen_space_verts[0],
			screen_space_verts[1],
			screen_space_verts[2],
			shader
		);
	}

	shader.p_FrameUniforms = nullptr;
	shader.p_DrawUniforms = nullptr;
	printf("Vertex'z axis Min %f\n", _vertex_min);
	printf("Vertex'z axis Max %f\n", _vertex_max);
	printf("Clip'z axis Min %f\n", _clip_min);
	printf("Clip'z axis Max %f\n", _clip_max);
	printf("Screen'z axis Min %f\n", _screen_min);
	printf("Screen'z axis Max %f\n", _screen_max);

	printf("----------------------------------\n\n");
	_vertex_min = 10000.0f;
	_vertex_max = -10000.0f;
	_clip_min = 10000.0f;
	_clip_max = -10000.0f;
	_screen_min = 10000.0f;
	_screen_max = -10000.0f;
}

// Bresehame 算法
void Renderer::DrawLine(int x0, int y0, int x1, int y1, const TGAColor& color)
{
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

/**
 * @brief 2D平面上画线段
 * @param v0、v1 起始点，结束点——都以像素点的整数形式表现，范围：0~image.width/height
 */
void Renderer::DrawLine(const vec2f& v0, const vec2f& v1, const TGAColor& color)
{
	DrawLine(v0.x, v0.y, v1.x, v1.y, color);
}

void Renderer::DrawTriangleFrame(const triangle2Df& tri, const TGAColor& color)
{
	DrawLine(tri[0], tri[1], color);
	DrawLine(tri[1], tri[2], color);
	DrawLine(tri[2], tri[0], color);
}

void Renderer::RasterizeTriangle(const Vertex& v0, const Vertex& v1, const Vertex& v2, IShader& shader)
{
	// --- 准备工作 ---
	// 输入的 v0, v1, v2 的 position 已经是屏幕空间坐标了 (x, y, z_depth)

	// 创建一个临时的2D三角形，专门用于计算屏幕空间的重心坐标
	triangle2Df tri_screen = {
		{v0.position.x, v0.position.y},
		{v1.position.x, v1.position.y},
		{v2.position.x, v2.position.y}
	};

	Bbox bbox = GetBbox(tri_screen); // GetBbox 现在应该接收 triangle2Df

	// 为了透视校正，我们需要每个顶点在裁剪空间中的 1/w 值。
	// 这个值必须在 vertex shader 中计算，并存入 Vertex 结构体。
	// 我们假设 Vertex 结构体现在有了一个 `float one_over_w;` 成员。
	// 并且它已经在 DrawModel -> shader.vertex -> clip_to_screen 流程中被正确填充了。

	// --- 遍历包围盒 ---
	for (int x = bbox.minVec.x; x <= bbox.maxVec.x; x++) {
		for (int y = bbox.minVec.y; y <= bbox.maxVec.y; y++) {

			vec2f P = { (float)x, (float)y };
			vec3f bc_screen = Barycentric(P, tri_screen); // 用2D数据计算
			if (bc_screen.x < 0 || bc_screen.y < 0 || bc_screen.z < 0) continue;

			// --- 1. 正确的深度插值 (线性插值深度缓冲值) ---
			// v.position.z 存储的是已经映射到 [0, 1] 的深度值，可以直接线性插值
			float z_interpolated = v0.position.z * bc_screen[0] +
				v1.position.z * bc_screen[1] +
				v2.position.z * bc_screen[2];

			// --- 2. 深度测试（正数深度，越大越远） ---
			if (z_interpolated < m_ZBuffer[x + y * m_Width]  ) {

				// --- 3. 透视校正插值 (为 Fragment Shader 准备) ---
				// a) 插值 1/w
				float one_over_w_interpolated = v0.one_over_w * bc_screen[0] +
					v1.one_over_w * bc_screen[1] +
					v2.one_over_w * bc_screen[2];
				// b) 计算透视校正后的重心坐标
				vec3f bc_perspective;
				bc_perspective[0] = (v0.one_over_w * bc_screen[0]) / one_over_w_interpolated;
				bc_perspective[1] = (v1.one_over_w * bc_screen[1]) / one_over_w_interpolated;
				bc_perspective[2] = (v2.one_over_w * bc_screen[2]) / one_over_w_interpolated;

				// --- 4. 调用 Fragment Shader ---
				TGAColor final_color;
				// 将透视校正后的重心坐标传递给 fragment shader！
				if (shader.fragment(bc_perspective, final_color)) {
					m_ZBuffer[x + y * m_Width] = z_interpolated;
					m_Target.set(x, y, final_color);
				}
			}
		}
	}
}

void Renderer::RasterizeTriangle_without_w_correct(const Vertex& v0, const Vertex& v1, const Vertex& v2, IShader& shader)
{
	triangle3Df tri = { v0.position,v1.position,v2.position };
	triangle2Df _tri = drop_z(tri);
	Bbox bbox = GetBbox(_tri);

	for (int x = bbox.minVec.x; x <= bbox.maxVec.x; x++) {
		for (int y = bbox.minVec.y; y <= bbox.maxVec.y; y++) {
			// 得到z深度值
			vec3f P{ (float)x,(float)y,0.0f };
			vec3f bc_screen = Barycentric(P, tri);
			if (bc_screen.x < 0 || bc_screen.y < 0 || bc_screen.z < 0) continue;
			for (int i = 0; i < 3; i++) P.z += tri.vertices[i].z * bc_screen[i];

			// 调用 fragment shader 得到color
			TGAColor color(0, 4);
			shader.fragment(bc_screen, color);

			// 正数深度值
			if (m_ZBuffer[int(P.x + P.y * m_Width)] > P.z) {
				m_ZBuffer[int(P.x + P.y * m_Width)] = P.z;
				m_Target.set(P.x, P.y, color);
			}
		}
	}

}

Bbox Renderer::GetBbox(const triangle2Df& tri)
{
	vec2f minVec{ (float)(m_Width - 1), (float)(m_Height - 1) };
	vec2f maxVec{ 0, 0 };
	for (int i = 0; i < TRI_DIM; i++) {
		minVec.x = std::max(0.0f, std::min(minVec.x, tri.vertices[i].x));
		maxVec.x = std::min((float)(m_Width - 1), std::max(maxVec.x, tri.vertices[i].x));
		minVec.y = std::max(0.0f, std::min(minVec.y, tri.vertices[i].y));
		maxVec.y = std::min((float)(m_Height - 1), std::max(maxVec.y, tri.vertices[i].y));
	}
	return { minVec, maxVec };
}

vec3f Renderer::clip_to_screen(const vec4f& clip_coords, int width, int height)
{
	// 1. 透视除法：从齐次裁剪空间坐标 (x, y, z, w) 转换到 NDC
	// 只有 w 不为 0 时才能进行除法，通常 w 在投影后不会是 0
	if (clip_coords.w == 0.0f) {
		throw std::runtime_error("w cannot be zero");
	}

	vec3f ndc_coords;
	ndc_coords.x = clip_coords.x / clip_coords.w;
	ndc_coords.y = clip_coords.y / clip_coords.w;
	ndc_coords.z = clip_coords.z / clip_coords.w;

	// 此时 ndc_coords 的 x, y, z 分量都处于 [-1, 1] 的范围内
	// x = -1 代表屏幕左侧，x = 1 代表屏幕右侧
	// y = -1 代表屏幕底部，y = 1 代表屏幕顶部
	// z = -1 代表 near plane，z = 1 代表 far plane

	// 2. 视口变换：从 NDC 坐标映射到屏幕像素坐标
	// 屏幕坐标系通常是：左上角 (0, 0)，x 轴向右，y 轴向下
	// 而 NDC 的 y 轴是向上的，所以需要一个反转操作

	vec3f screen_coords;

	// 转换 x 坐标：
	// ndc.x = -1 -> screen.x = 0
	// ndc.x =  1 -> screen.x = width
	// 变换公式为：screen.x = (ndc.x + 1) * 0.5 * width
	screen_coords.x = (ndc_coords.x + 1.0f) * 0.5f * static_cast<float>(width);

	// 转换 y 坐标（注意 y 轴方向）：
	// ndc.y = -1 -> screen.y = height
	// ndc.y =  1 -> screen.y = 0
	// 变换公式为：screen.y = (1 - ndc.y) * 0.5 * height
	screen_coords.y = (1.0f - ndc_coords.y) * 0.5f * static_cast<float>(height);

	// 转换 z 坐标：
	// z 坐标通常用于深度测试（Z-Buffer）
	// ndc.z = -1 -> 0（近平面）
	// ndc.z =  1 -> 1（远平面）
	// 变换公式为：screen.z = (ndc.z + 1) * 0.5
	screen_coords.z = (ndc_coords.z + 1.0f) * 0.5f ;

	// Attention
	//screen_coords.z = clip_coords.z;
	return screen_coords;
}

bool Renderer::BackfaceCulling(const Vertex* screen_space_verts)
{
	// 在屏幕空间中，通过判断三角形的环绕顺序来剔除背面
	vec3f v0_screen = screen_space_verts[0].position;
	vec3f v1_screen = screen_space_verts[1].position;
	vec3f v2_screen = screen_space_verts[2].position;
	vec3f nn = cross((v2_screen - v0_screen), (v1_screen - v0_screen));

	// 如果叉乘的z分量为负，说明它背向我们 (在右手坐标系的屏幕空间中)
	if (nn.z < 0) {
		return true;
	}
	return false;
}
