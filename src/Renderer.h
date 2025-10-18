#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include "Mesh.h"
#include "Shader.h"

class Renderer
{
public:
    Renderer();
    ~Renderer();

    void uploadMesh(Mesh &mesh);
    void drawMesh(const Mesh &mesh, const glm::mat4 &mvp);

private:
    GLuint VAO, VBO;
    Shader *shader;
};
