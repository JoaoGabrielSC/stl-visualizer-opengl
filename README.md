# STL Viewer (Opengl)

STL Viewer is a graphical application designed to visualize 3D models in STL (Stereolithography) format. It leverages modern OpenGL and the ImGui library to provide an interactive and user-friendly interface for exploring 3D objects.

## Features

- **3D Model Rendering**: Load and render STL files with support for camera controls.
- **Interactive GUI**: Adjust settings and interact with the 3D scene using ImGui.
- **Orbit Controls**: Rotate, zoom, and pan the camera around the model.
- **Customizable View**: Modify the view parameters such as scale, rotation, and position.

## GUI Preview

Below is a conceptual preview of the GUI layout (refer to `docs/image.png` for the actual design):

![GUI Preview](docs/image.png)

## Dependencies

- **GLFW**: For window and input management.
- **GLM**: For mathematical operations.
- **Assimp**: For loading 3D models.
- **ImGui**: For the graphical user interface.
- **OpenGL**: For rendering.

## Build Instructions

1. Ensure you have the required dependencies installed:
   - GLFW
   - GLM
   - Assimp
   - OpenGL

2. Clone the repository:

   ```bash
   git clone <repository-url>
   cd project
   ```

3. Build the project using `make`:

   ```bash
   make
   ```

4. Run the application:

   ```bash
   ./STLViewer
   ```

## File Structure

- `src/`: Contains the source code for the application.
- `include/`: Header files for the project.
- `third_party/`: External libraries such as ImGui.
- `assets/`: STL files and other resources.
- `docs/`: Documentation and design assets.

---

Happy 3D viewing!
