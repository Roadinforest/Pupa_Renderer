#pragma once

#include "geometry.h"
#include "tgaimage.h"
#include "vertex.h"
#include <vector>

class Model {
    std::vector<vec3f> verts = {};    // array of vertices        
    std::vector<vec3f> norms = {};    // array of normal vectors 
    std::vector<vec2f> tex = {};      // array of tex coords    

    std::vector<int> facet_vrt = {}; //  per-triangle indices in the above arrays,
    std::vector<int> facet_nrm = {}; //  the size is supposed to be
    std::vector<int> facet_tex = {}; //  nfaces()*3

    TGAImage diffusemap  = {};       // diffuse color texture
    TGAImage normalmap   = {};       // normal map texture
    TGAImage specularmap = {};       // specular texture
public:
    Model(const std::string filename);
    int nverts() const; // number of vertices
    int nfaces() const; // number of triangles
    vec3f vert(const int i) const;                          // 0 <= i < nverts()
    vec3f vert(const int iface, const int nthvert) const;   // 0 <= iface <= nfaces(), 0 <= nthvert < 3
    vec3f normal(const int iface, const int nthvert) const; // normal coming from the "vn x y z" entries in the .obj file
    vec3f normal(const vec2i &uv) const;                     // normal vector from the normal map texture
    vec2f uv(const int iface, const int nthvert) const;     // uv coordinates of triangle corners
    const TGAImage& diffuse() const;
    const TGAImage& specular() const;
    Vertex loadVertex(int iface, int nthvert)const;

private:
    inline void load_texture(const std::string texfile, TGAImage &img) {
        std::cout << "texture file " << texfile << " loading " << (img.read_tga_file(texfile.c_str()) ? "ok" : "failed") << std::endl;
    };
};

