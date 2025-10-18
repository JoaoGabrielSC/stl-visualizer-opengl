#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <string>

struct Vertex
{
    glm::vec3 position;
    glm::vec3 normal;
};

class Mesh
{
public:
    std::vector<Vertex> vertices;

    // Mesh bounding information (computed on load)
    glm::vec3 center = glm::vec3(0.0f);
    float radius = 1.0f;

    // Load STL file into vertices
    bool loadSTL(const std::string &path);

    glm::vec3 getCenter() const { return center; }
    float getRadius() const { return radius; }
};
