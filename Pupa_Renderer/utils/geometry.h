#pragma once
#include <cmath>
#include <cassert>
#include <iostream>

template<int n> struct vec {
	float data[n] = { 0 };
	float& operator[](const int i) { assert(i >= 0 && i < n); return data[i]; }
	float  operator[](const int i) const { assert(i >= 0 && i < n); return data[i]; }

	vec(std::initializer_list<float> list) {
		assert(list.size() == n && "Initializer list size must match vector dimension!");
		int i = 0;
		for (float val : list) {
			data[i++] = val;
		}
	}
};

// Dot Produce
template<int n> float operator*(const vec<n>& lhs, const vec<n>& rhs) {
	float ret = 0;                         // N.B. Do not ever, ever use such for loops! They are highly confusing.
	for (int i = n; i--; ret += lhs[i] * rhs[i]); // Here I used them as a tribute to old-school game programmers fighting for every CPU cycle.
	return ret;                             // Once upon a time reverse loops were faster than the normal ones, it is not the case anymore.
}

// Cross Product
template<int n> vec<n> operator^(const vec<n>& lhs, const vec<n>& rhs) {
    static_assert(n == 3, "Cross product is only defined for 3-dimensional vectors.");

    vec<3> result;
    result[0] = lhs[1] * rhs[2] - lhs[2] * rhs[1];
    result[1] = lhs[2] * rhs[0] - lhs[0] * rhs[2];
    result[2] = lhs[0] * rhs[1] - lhs[1] * rhs[0];

    return result;
}


template<int n> vec<n> operator+(const vec<n>& lhs, const vec<n>& rhs) {
	vec<n> ret = lhs;
	for (int i = n; i--; ret[i] += rhs[i]);
	return ret;
}

template<int n> vec<n> operator-(const vec<n>& lhs, const vec<n>& rhs) {
	vec<n> ret = lhs;
	for (int i = n; i--; ret[i] -= rhs[i]);
	return ret;
}

template<int n> vec<n> operator*(const vec<n>& lhs, const float& rhs) {
	vec<n> ret = lhs;
	for (int i = n; i--; ret[i] *= rhs);
	return ret;
}

template<int n> vec<n> operator*(const float& lhs, const vec<n>& rhs) {
	return rhs * lhs;
}

template<int n> vec<n> operator/(const vec<n>& lhs, const float& rhs) {
	vec<n> ret = lhs;
	for (int i = n; i--; ret[i] /= rhs);
	return ret;
}

template<int n> std::ostream& operator<<(std::ostream& out, const vec<n>& v) {
	out << "(";
		for (int i = 0; i < n - 1; i++) out << v[i] << ";";
	out << v[n - 1] << ")";
	return out;
}

template<> struct vec<2> {
	float x = 0, y = 0;
	float& operator[](const int i) { assert(i >= 0 && i < 2); return i ? y : x; }
	float  operator[](const int i) const { assert(i >= 0 && i < 2); return i ? y : x; }
};

template<> struct vec<3> {
	float x = 0, y = 0, z = 0;
	float& operator[](const int i) { assert(i >= 0 && i < 3); return i ? (1 == i ? y : z) : x; }
	float  operator[](const int i) const { assert(i >= 0 && i < 3); return i ? (1 == i ? y : z) : x; }
};

template<> struct vec<4> {
	float x = 0, y = 0, z = 0, w = 0;
	float& operator[](const int i) { assert(i >= 0 && i < 4); return i < 2 ? (i ? y : x) : (2 == i ? z : w); }
	float  operator[](const int i) const { assert(i >= 0 && i < 4); return i < 2 ? (i ? y : x) : (2 == i ? z : w); }
	vec<2> xy()  const { return { x, y }; }
	vec<3> xyz() const { return { x, y, z }; }
};

typedef vec<2> vec2;
typedef vec<3> vec3;
typedef vec<4> vec4;

template<int n> float norm(const vec<n>& v) {
	return std::sqrt(v * v);
}

template<int n> vec<n> normalized(const vec<n>& v) {
	return v / norm(v);
}

inline vec3 cross(const vec3& v1, const vec3& v2) {
	return { v1.y * v2.z - v1.z * v2.y, v1.z * v2.x - v1.x * v2.z, v1.x * v2.y - v1.y * v2.x };
}

template<int n> struct dt;

template<int nrows, int ncols> struct mat {
	vec<ncols> rows[nrows] = { {} };

	vec<ncols>& operator[] (const int idx) { assert(idx >= 0 && idx < nrows); return rows[idx]; }
	const vec<ncols>& operator[] (const int idx) const { assert(idx >= 0 && idx < nrows); return rows[idx]; }

	float det() const {
		return dt<ncols>::det(*this);
	}

	float cofactor(const int row, const int col) const {
		mat<nrows - 1, ncols - 1> submatrix;
		for (int i = nrows - 1; i--; )
			for (int j = ncols - 1; j--; submatrix[i][j] = rows[i + int(i >= row)][j + int(j >= col)]);
		return submatrix.det() * ((row + col) % 2 ? -1 : 1);
	}

	mat<nrows, ncols> invert_transpose() const {
		mat<nrows, ncols> adjugate_transpose; // transpose to ease determinant computation, check the last line
		for (int i = nrows; i--; )
			for (int j = ncols; j--; adjugate_transpose[i][j] = cofactor(i, j));
		return adjugate_transpose / (adjugate_transpose[0] * rows[0]);
	}

	mat<nrows, ncols> invert() const {
		return invert_transpose().transpose();
	}

	mat<ncols, nrows> transpose() const {
		mat<ncols, nrows> ret;
		for (int i = ncols; i--; )
			for (int j = nrows; j--; ret[i][j] = rows[j][i]);
		return ret;
	}
};

template<int nrows, int ncols> vec<ncols> operator*(const vec<nrows>& lhs, const mat<nrows, ncols>& rhs) {
	return (mat<1, nrows>{{lhs}}*rhs)[0];
}

template<int nrows, int ncols> vec<nrows> operator*(const mat<nrows, ncols>& lhs, const vec<ncols>& rhs) {
	vec<nrows> ret;
	for (int i = nrows; i--; ret[i] = lhs[i] * rhs);
	return ret;
}

template<int R1, int C1, int C2>mat<R1, C2> operator*(const mat<R1, C1>& lhs, const mat<C1, C2>& rhs) {
	mat<R1, C2> result;
	for (int i = R1; i--; )
		for (int j = C2; j--; )
			for (int k = C1; k--; result[i][j] += lhs[i][k] * rhs[k][j]);
	return result;
}

template<int nrows, int ncols>mat<nrows, ncols> operator*(const mat<nrows, ncols>& lhs, const float& val) {
	mat<nrows, ncols> result;
	for (int i = nrows; i--; result[i] = lhs[i] * val);
	return result;
}

template<int nrows, int ncols>mat<nrows, ncols> operator/(const mat<nrows, ncols>& lhs, const float& val) {
	mat<nrows, ncols> result;
	for (int i = nrows; i--; result[i] = lhs[i] / val);
	return result;
}

template<int nrows, int ncols>mat<nrows, ncols> operator+(const mat<nrows, ncols>& lhs, const mat<nrows, ncols>& rhs) {
	mat<nrows, ncols> result;
	for (int i = nrows; i--; )
		for (int j = ncols; j--; result[i][j] = lhs[i][j] + rhs[i][j]);
	return result;
}

template<int nrows, int ncols>mat<nrows, ncols> operator-(const mat<nrows, ncols>& lhs, const mat<nrows, ncols>& rhs) {
	mat<nrows, ncols> result;
	for (int i = nrows; i--; )
		for (int j = ncols; j--; result[i][j] = lhs[i][j] - rhs[i][j]);
	return result;
}

template<int nrows, int ncols> std::ostream& operator<<(std::ostream& out, const mat<nrows, ncols>& m) {
	for (int i = 0; i < nrows; i++) out << m[i] << std::endl;
	return out;
}

template<int n> struct dt { // template metaprogramming to compute the determinant recursively
	static float det(const mat<n, n>& src) {
		float ret = 0;
		for (int i = n; i--; ret += src[0][i] * src.cofactor(0, i));
		return ret;
	}
};

template<> struct dt<1> {   // template specialization to stop the recursion
	static float det(const mat<1, 1>& src) {
		return src[0][0];
	}
};

