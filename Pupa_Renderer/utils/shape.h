#pragma once

#include "utils/geometry.h" 
#include "utils/vertex.h"
#include <initializer_list>
#include <algorithm>
#include <cassert>

constexpr int TRI_DIM = 3;

/**
 * @brief 集成了Vertex的高级Triangle
 */
struct Triangle
{
    Vertex vertices[3];

	Triangle(std::initializer_list<Vertex> list) {
		assert(list.size() == 3);
		auto list_it = list.begin();
		for (int i = 0; i < 3; i++) {
			vertices[i] = *list_it;
			list_it++;
		}
	}

	Triangle() = default;

	Vertex& operator[](int i) { return vertices[i]; }
	const Vertex& operator[](int i) const { return vertices[i]; }
};


/**
 * @brief 仅仅存储顶点位置信息的triangle
 */
template <typename VertexType> // 顶点的类型是可变的
struct triangle
{
    VertexType vertices[3];

	triangle(std::initializer_list<VertexType> list) {
		assert(list.size() == 3);
		auto list_it = list.begin();
		for (int i = 0; i < 3; i++) {
			vertices[i] = *list_it;
			list_it++;
		}
	}

	triangle() = default;

	VertexType& operator[](int i) { return vertices[i]; }
	const VertexType& operator[](int i) const { return vertices[i]; }
};

using triangle2Df = triangle<vec2f>; // 屏幕空间的浮点三角形
using triangle3Df = triangle<vec3f>; // 世界空间的三维三角形
using triangle2Di = triangle<vec2i>; // 屏幕空间的整数三角形 (用于光栅化)
using triangle4Df = triangle<vec4f>; // 齐次坐标空间的三角形

template<typename T>
inline triangle<vec<2, T>> drop_z(const triangle<vec<3, T>>& tri3d)
{
	return triangle<vec<2, T>>{
		{ tri3d[0].x, tri3d[0].y },
		{ tri3d[1].x, tri3d[1].y },
		{ tri3d[2].x, tri3d[2].y }
	};
}

template<int n>
inline triangle<vec<n, int>> pixel_cast(const triangle<vec<n, float>>& tri_f)
{
	triangle<vec<n, int>> tri_i;
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < n; ++j) {
			tri_i[i][j] = static_cast<int>(tri_f[i][j] + 0.5f);
		}
	}
	return tri_i;
}

template<int n>
inline triangle<vec<n, float>> float_cast(const triangle<vec<n, int>>& tri_i)
{
	triangle<vec<n, float>> tri_f;
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < n; ++j) {
			tri_f[i][j] = static_cast<float>(tri_i[i][j]);
		}
	}
	return tri_f;
}

struct Bbox
{
	vec2f minVec;
	vec2f maxVec;
};