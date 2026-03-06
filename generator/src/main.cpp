#include <cstring>
#include <fstream>
#include <glm/glm.hpp>
#include <iostream>
#include <vector>

#include "Generator.hpp"

const std::string default_folder = "assets/models/";

void usage() {
  std::cout << "Usage: generator <shape> <parameters>" << std::endl;
  std::cout << "  plane <length> <divisions>" << std::endl;
  std::cout << "  box <size> <divisions>" << std::endl;
  std::cout << "  sphere <radius> <slices> <stacks>" << std::endl;
  std::cout << "  cone <radius> <height> <slices> <stacks>" << std::endl;
  std::cout << "  cylinder <radius> <height> <slices> " << std::endl;
  std::cout << "  torus <inner_radius> <outer_radius> <slices> <stacks>"
            << std::endl;
}

Model selectCommand(const char* args[]) {
  Model vertices;
  if (strcmp(args[1], "plane") == 0) {
    float length = atof(args[2]);
    int divisions = atoi(args[3]);
    vertices = generator::generatePlane(length, divisions);
  } else if (strcmp(args[1], "box") == 0) {
    float size = atof(args[2]);
    int divisions = atoi(args[3]);
    vertices = generator::generateBox(size, divisions);
  } else if (strcmp(args[1], "sphere") == 0) {
    float radius = atof(args[2]);
    int slices = atoi(args[3]);
    int stacks = atoi(args[4]);
    vertices = generator::generateSphere(radius, slices, stacks);
  } else if (strcmp(args[1], "cone") == 0) {
    float radius = atof(args[2]);
    float height = atof(args[3]);
    int slices = atoi(args[4]);
    int stacks = atoi(args[5]);
    vertices = generator::generateCone(radius, height, slices, stacks);
  } else if (strcmp(args[1], "cylinder") == 0) {
    float radius = atof(args[2]);
    float height = atof(args[3]);
    int slices = atoi(args[4]);
    int stacks = atoi(args[5]);
    vertices = generator::generateCylinder(radius, height, slices, stacks);
  } else if (strcmp(args[1], "torus") == 0) {
    float innerRadius = atof(args[2]);
    float outerRadius = atof(args[3]);
    int slices = atoi(args[4]);
    int stacks = atoi(args[5]);
    vertices =
        generator::generateTorus(outerRadius, innerRadius, slices, stacks);
  } else {
    std::cerr << "Comando desconhecido: " << args[1] << std::endl;
    usage();
    exit(1);
  }
  return vertices;
}

void saveTo3DFile(std::string& filename, const Model& vertices) {
  const std::string path = default_folder + filename;
  std::ofstream file(path);

  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << " for writing."
              << std::endl;
    return;
  }

  for (const auto& vertex : vertices.vertexes) {
    file << "v " << vertex.x << " " << vertex.y << " " << vertex.z << "\n";
  }
  for (size_t i = 0; i < vertices.indexes.size(); i += 3) {
    // OBJ indices start at 1, not at 0
    unsigned int i1 = vertices.indexes[i] + 1;
    unsigned int i2 = vertices.indexes[i + 1] + 1;
    unsigned int i3 = vertices.indexes[i + 2] + 1;
    file << "f " << i1 << " " << i2 << " " << i3 << "\n";
  }


  file.close();
  std::cout << "File saved: " << filename << std::endl;
}

int main(const int argc, const char* argv[]) {
  if (argc < 2) {
    usage();
    return 1;
  }

  std::string outputFile = argv[argc - 1];

   Model vertices = selectCommand(argv);

  saveTo3DFile(outputFile, vertices);

  return 0;
}
