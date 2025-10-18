#include "Mesh.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <iostream>

bool Mesh::loadSTL(const std::string &path)
{
    Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(path,
                                             aiProcess_Triangulate | aiProcess_GenNormals);

    if (!scene || !scene->HasMeshes())
    {
        std::cerr << "Error loading STL: " << path << "\n";
        return false;
    }

    const aiMesh *mesh = scene->mMeshes[0];
    vertices.clear();

    // Assimp provides faces (triangles after aiProcess_Triangulate).
    // We need to expand faces into a triangle list so glDrawArrays(GL_TRIANGLES)
    // draws correctly. Many formats use indexed vertices; uploading only the
    // unique vertex list will not produce the correct triangle order.
    for (unsigned int f = 0; f < mesh->mNumFaces; ++f)
    {
        const aiFace &face = mesh->mFaces[f];
        if (face.mNumIndices != 3)
            continue; // skip non-triangle faces just in case

        for (unsigned int i = 0; i < 3; ++i)
        {
            unsigned int idx = face.mIndices[i];
            Vertex v;
            v.position = glm::vec3(mesh->mVertices[idx].x,
                                   mesh->mVertices[idx].y,
                                   mesh->mVertices[idx].z);

            if (mesh->HasNormals())
            {
                v.normal = glm::vec3(mesh->mNormals[idx].x,
                                     mesh->mNormals[idx].y,
                                     mesh->mNormals[idx].z);
            }
            else
            {
                v.normal = glm::vec3(0.0f, 0.0f, 0.0f);
            }

            vertices.push_back(v);
        }
    }

    // Compute center and radius
    if (!vertices.empty())
    {
        glm::vec3 minv = vertices[0].position;
        glm::vec3 maxv = vertices[0].position;
        for (const auto &v : vertices)
        {
            minv = glm::min(minv, v.position);
            maxv = glm::max(maxv, v.position);
        }
        glm::vec3 c = (minv + maxv) * 0.5f;
        float r = 0.0f;
        for (const auto &v : vertices)
        {
            r = glm::max(r, glm::length(v.position - c));
        }
        // store in mesh object
        // mesh is non-const here
        this->center = c;
        this->radius = r;
    }

    return true;
}
