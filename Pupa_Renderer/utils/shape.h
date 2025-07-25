#pragma once

#include "utils/geometry.h" 
#include <array>
#include <initializer_list>
#include <algorithm>
#include <cassert>

constexpr int TRI_DIM = 3;

struct triangle
{
    std::array<vec2f, TRI_DIM> vertices;

    triangle(std::initializer_list<vec2f> list) {
        assert(list.size() == TRI_DIM && "Initializer list size must match triangle dimension!");
        std::copy(list.begin(), list.end(), vertices.begin());
    }

    triangle() = default;

	vec2f& operator[](int i) { assert(i >= 0 && i < TRI_DIM); return vertices[i]; }
	const vec2f& operator[](int i) const { assert(i >= 0 && i < TRI_DIM); return vertices[i]; }
};

struct Bbox
{
	vec2f minVec;
	vec2f maxVec;
};