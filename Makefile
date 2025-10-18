# Makefile for STLViewer project with ImGui

CXX = g++
CXXFLAGS = -std=c++17 \
           -Iinclude \
           -Iinclude/glad \
           -I/usr/local/include \
           -Ithird_party/imgui \
           -Ithird_party/imgui/backends

LDFLAGS = -lglfw -lglm -lassimp -framework OpenGL

SRC = src/main.cpp \
      src/Renderer.cpp \
      src/Mesh.cpp \
      src/SimObject.cpp \
      src/Shader.cpp \
      src/glad.c \
      third_party/imgui/imgui.cpp \
      third_party/imgui/imgui_draw.cpp \
      third_party/imgui/imgui_widgets.cpp \
      third_party/imgui/imgui_tables.cpp \
      third_party/imgui/imgui_demo.cpp \
      third_party/imgui/backends/imgui_impl_glfw.cpp \
      third_party/imgui/backends/imgui_impl_opengl3.cpp

OBJ = $(SRC:.cpp=.o)
OBJ := $(OBJ:.c=.o)

TARGET = STLViewer

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.c
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET)
