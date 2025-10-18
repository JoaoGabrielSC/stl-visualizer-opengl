#include "Renderer.h"
#include "Shader.h"
#include <glm/gtc/matrix_transform.hpp>

Renderer::Renderer()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    shader = new Shader("shaders/basic.vert", "shaders/basic.frag");
}

Renderer::~Renderer()
{
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    delete shader;
}

void Renderer::uploadMesh(Mesh &mesh)
{
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(Vertex),
                 mesh.vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Renderer::drawMesh(const Mesh &mesh, const glm::mat4 &mvp)
{
    shader->use();
    shader->setMat4("uMVP", mvp);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, mesh.vertices.size());
    glBindVertexArray(0);
}
