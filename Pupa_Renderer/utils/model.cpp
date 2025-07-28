#include <sstream>
#include "model.h"

Model::Model(const std::string filename) {
    std::ifstream in;
    in.open(filename, std::ifstream::in);
    if (in.fail())
    {
        throw "Model class loads file fails!!!";
    }
    std::string line;
    while (!in.eof()) {
        std::getline(in, line);
        std::istringstream iss(line.c_str());
        char trash;
        if (!line.compare(0, 2, "v ")) {           // vertex 顶点位置
            iss >> trash;
            vec3f v;
            for (int i : {0,1,2}) iss >> v[i];
            verts.push_back(v);
        } else if (!line.compare(0, 3, "vn ")) {   // vertex 法线方向
            iss >> trash >> trash;
            vec3f n;
            for (int i : {0,1,2}) iss >> n[i];
            norms.push_back(normalized(n));
        } else if (!line.compare(0, 3, "vt ")) {   // texture 纹理坐标
            iss >> trash >> trash;
            vec2f uv;
            for (int i : {0,1}) iss >> uv[i];
            tex.push_back({uv.x, 1-uv.y});
        }  else if (!line.compare(0, 2, "f ")) {   // face 三角面数据集合
            int f,t,n, cnt = 0;
            iss >> trash;
			//f 24/1/24 25/2/25 26/3/26
            while (iss >> f >> trash >> t >> trash >> n) {
                facet_vrt.push_back(--f); // Obj索引从1开始，这里要-1才能对应得上
                facet_tex.push_back(--t);
                facet_nrm.push_back(--n);
                cnt++;
            }
            if (3!=cnt) {
                std::cerr << "Error: the obj file is supposed to be triangulated" << std::endl;
                return;
            }
        }
    }
    std::cerr << "# v# " << nverts() << " f# "  << nfaces() << " vt# " << tex.size() << " vn# " << norms.size() << std::endl;

    auto load_texture = [&filename](const std::string suffix, TGAImage &img) {
        size_t dot = filename.find_last_of(".");
        if (dot==std::string::npos) return;
        std::string texfile = filename.substr(0,dot) + suffix;
        std::cerr << "texture file " << texfile << " loading " << (img.read_tga_file(texfile.c_str()) ? "ok" : "failed") << std::endl;
    };

    load_texture("_diffuse.tga",    diffusemap );
    load_texture("_nm_tangent.tga", normalmap  );
    load_texture("_spec.tga",       specularmap);
}

const TGAImage& Model::diffuse()  const { return diffusemap;  }
const TGAImage& Model::specular() const { return specularmap; }

Vertex Model::loadVertex(int iface, int nthvert)const
{
	Vertex vertex;
	// 位置
	vertex.position = vert(iface, nthvert);

	// 纹理
	vec2f t = uv(iface, nthvert);
	vertex.texcoord = t;
	vertex.color = diffuse().get(diffuse().get_width() * t.x, diffuse().get_height() * t.y);

	// 顶点法线(模型空间中)
	vertex.normal = normal(iface, nthvert);

    return vertex;
}

int Model::nverts() const { return verts.size(); }
int Model::nfaces() const { return facet_vrt.size() / 3; }

vec3f Model::vert(const int i) const {
	return verts[i];
}

vec3f Model::vert(const int iface, const int nthvert) const {
	return verts[facet_vrt[iface * 3 + nthvert]];
}

vec3f Model::normal(const vec2i& uvf) const {
	TGAColor c = normalmap.get(uvf[0] * normalmap.get_width(), uvf[1] * normalmap.get_height());
	return vec3f{ (float)c.b,(float)c.g,(float)c.r } *2.0f / 255.0f - vec3f{ 1,1,1 };
}

vec2f Model::uv(const int iface, const int nthvert) const {
	return tex[facet_tex[iface * 3 + nthvert]];
}

vec3f Model::normal(const int iface, const int nthvert) const {
	return norms[facet_nrm[iface * 3 + nthvert]];
}

