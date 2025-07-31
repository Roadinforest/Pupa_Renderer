#include "utils/tgaimage.h"
#include "Renderer2D.h" 
#include "Renderer.h" 
#include "shaders/FlatShader.h" 
#include "Transform.h"
#include <iostream>
#include <vector>

const TGAColor white = TGAColor(255, 255, 255, 255);
const TGAColor red = TGAColor(255, 0, 0, 255); 


int main(int argc, char** argv)
{
	int width = 800;
	int height = 800;
	TGAImage image(width, height, TGAImage::RGB);
	//Renderer2D renderer(image);
	Renderer renderer(image);

	FlatShader shader;
	shader.uniform_BaseColor = White;

	Model model("obj/african_head.obj");

	Transform t;
	t.scale({2,1,1});
	//t.rotate({0, 1, 1}, 2.0f);
	t.translate({ 1,1,0.3 });
	//mat4 model_matrix= mat4::identity();
	mat4 model_matrix= t.get_model_matrix();

	renderer.DrawModel(model, model_matrix , shader);
	//renderer.DrawModel("obj/african_head.obj");
	//image.flip_vertically(); // i want to have the origin at the left bottom corner of the image
	image.write_tga_file("output/output_test.tga");
	return 0;
}