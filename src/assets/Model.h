#pragma once
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "scene/Transform.h"
using namespace std;
#include "assets/Mesh.h"
#include "gl/Shader.h"


class Model
{
public:
    Model(std::string const& path);
    Model();
    virtual void draw(const Shader* shader);
    virtual void draw();
    void addMesh(const Mesh& mesh);
    Transform* transform;
    virtual void setShaderRef(const Shader* shader);
    virtual ~Model();
    Material& GetMaterial();

protected:
    const Shader* m_shader;
    vector<Mesh> m_meshes;
    std::vector<Material> m_materials;
    unsigned int textureFromFile(const char* c_str, const string& string);

private:
    vector<Texture> m_textures_loaded;
    string m_directory;
    void loadModel(string const& path);
    void processNode(aiNode* node, const aiScene* scene);
    Mesh processMesh(aiMesh* mesh, const aiScene* scene);
    vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, string typeName);
};
