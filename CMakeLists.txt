cmake_minimum_required(VERSION 3.10)
project(STLViewer)

set(CMAKE_CXX_STANDARD 17)

# Include paths
include_directories(
    include        # your project headers
    include/glad   # glad + KHR
    /usr/local/include  # Homebrew libs (glm, assimp)
)

# Sources
set(SOURCES
    src/main.cpp
    src/Mesh.cpp
    src/Renderer.cpp
    src/SimObject.cpp
    src/Shader.cpp
    src/glad.c       # glad loader
)

# Add executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link libraries
target_link_libraries(${PROJECT_NAME} glfw glm assimp)
