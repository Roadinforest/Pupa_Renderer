#include "utils/tgaimage.h"
#include "Renderer2D.h" 
#include <iostream>

const TGAColor white = TGAColor(255, 255, 255, 255);
const TGAColor red = TGAColor(255, 0, 0, 255); 

int main()
{
    // 1. 准备渲染目标
	TGAImage image(100, 100, TGAImage::RGB);

    // 2. 创建一个绑定到该目标的渲染器
    Renderer2D renderer(image);

    // 3. 定义要绘制的形状
	triangle tri{ {1.0f, 1.0f}, {90.0f, 40.0f}, {40.0f, 90.0f} };

    // 4. 发出绘图指令
	renderer.DrawLine(0, 0, 50, 50, white);
	// renderer.DrawTriangleFrame(tri, red);
	renderer.DrawTriangle<DrawType::Bbox>(tri, red);

	// renderer.DrawTriangleBbox(tri, red);

    // 5. 输出结果
	image.flip_vertically();
	image.write_tga_file("output.tga");
	
     getchar(); 
	return 0;
}