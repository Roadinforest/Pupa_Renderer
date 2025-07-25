#pragma once

#include "utils/tgaimage.h"
#include "utils/shape.h" 
#include "utils/Model.h" 

#define DRAWMETHOD DrawType::Bbox   //画三角形方式

struct TGAColor;
struct triangle;

enum class DrawType
{
    Bbox = 0, Scan = 1
};

class Renderer2D
{
public:
    explicit Renderer2D(TGAImage& target);

    void DrawLine(int x0, int y0, int x1, int y1, const TGAColor& color);
    void DrawLine(const vec2f& v0, const vec2f& v1, const TGAColor& color);
    
    void DrawTriangleFrame(const triangle& tri, const TGAColor& color);
    void DrawModel(const char* objFilePath);

    template<DrawType t>
    void DrawTriangle(const triangle& tri, const TGAColor& color)
    {
        if constexpr(t == DrawType::Bbox)
        {
            DrawTriangleBbox(tri, color);
        }
        else if constexpr(t==DrawType::Scan)
        {
            DrawTriangleScan(tri, color);
        }
    }


private:
    void DrawTriangleBbox(const triangle& tri, const TGAColor& color);
    void DrawTriangleScan(const triangle& tri, const TGAColor& color);
    static Bbox GetBbox(const triangle& tri, const TGAImage& image);
    static vec3f Barycentric(const vec2i& P, const triangle& tri);
    static bool InsideTri(const vec2i& point, const triangle& tri);

private:
    TGAImage& m_Target; 
};
