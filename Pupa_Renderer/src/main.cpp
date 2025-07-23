#include "utils/tgaimage.h"
#include "utils/Shapes.h"
#include "utils/geometry.h"
#include <iostream>

const TGAColor white = TGAColor(255, 255, 255, 255);
const TGAColor red = TGAColor(255, 0, 0, 0);

int main()
{
	TGAImage image(100, 100, TGAImage::RGB);
	image.set(52, 41, red);

	vec2 v0{ 1.0f,1.0f };
	vec2 v1{ 100.0f,70.0f };
	vec2 v2{ 70.0f,80.0f };

	triangle tri{ v0,v1,v2 };

	Shape::DrawLine(0, 0, 50, 50, image, white);
	//Shape::DrawTriangle(v0, v1, v2, image, red);
	//Shape::DrawTriangleFrame(tri, image, red);
	//Shape::DrawTriangle<DrawType::Scan>(tri, image, red);
	Shape::DrawTriangle<DrawType::Bbox>(tri, image, red);

	image.flip_vertically();
	image.write_tga_file("output.tga");
	//std::cout << 1 + 1.0f << std::endl;
	getchar();
	return 0;
}