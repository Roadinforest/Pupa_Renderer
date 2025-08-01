#include "utils/tgaimage.h"
#include "Renderer2D.h" 
#include "Renderer.h" 
#include "shaders/FlatShader.h" 
#include "shaders/TextureShader.h" 
#include "Transform.h"
#include "Camera.h"
#include <iostream>
#include <vector>

const TGAColor white = TGAColor(255, 255, 255, 255);
const TGAColor red = TGAColor(255, 0, 0, 255); 
const TGAColor blue = TGAColor(0, 0, 125, 255); 


int main(int argc, char** argv)
{
	int width = 800;
	int height = 800;
	TGAImage image(width, height, TGAImage::RGB);
	//Renderer2D renderer(image);
	Renderer renderer(image);

	FlatShader shader;
	shader.uniform_BaseColor = white;

	TextureShader tex_shader;
	

	Model model("obj/diablo3_pose.obj");
	//Model model("obj/african_head.obj");

	Transform t;
	//t.scale({2,1,1});
	//t.rotate({0, 1, 0}, M_PI/2);
	//t.translate({ 1,1,0.3 });
	mat4 model_matrix= t.get_model_matrix();

	Camera camera({ 0,0,3 });
	camera.look_at({ 0,0,0 }, { 0,1,0 });
	//mat4 view_matrix = mat4::identity();
	//mat4 project_matrix= mat4::identity();

	camera.set_project_type(ProjectionType::Orthographic);
	mat4 view_matrix = camera.get_view_matrix();
	mat4 project_matrix= camera.get_projection_matrix();
	//renderer.SetLightDirection({ 3,0,0 });
	renderer.SetLightDirection({ 0,0,1 });
	renderer.SetViewProjectionMatrix(view_matrix, project_matrix);
	renderer.DrawModel(model, model_matrix , tex_shader);
	renderer.DrawLine({ 0,0 }, { 400,100 }, White);
	renderer.DrawTriangleFrame({ {0,0},{500,500},{700,700} }, White);
	image.write_tga_file("output/output_test_ortho.tga");

	image.clear();
	renderer.ClearZBuffer();
	camera.set_project_type(ProjectionType::Perspective);
	view_matrix = camera.get_view_matrix();
	project_matrix= camera.get_projection_matrix();
	renderer.SetViewProjectionMatrix(view_matrix, project_matrix);
	renderer.DrawModel(model, model_matrix , tex_shader);
	image.write_tga_file("output/output_test_perspect.tga");

	//image.flip_vertically(); // i want to have the origin at the left bottom corner of the image
	getchar();
	return 0;
}