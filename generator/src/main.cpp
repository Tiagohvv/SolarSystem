#include <cstring>
#include <fstream>
#include <glm/glm.hpp>
#include <iostream>
#include <vector>

#include "Generator.hpp"

const std::string default_folder = "assets/models/";

using glm::vec3;
using std::vector;

void usage() {
  std::cout << "Usage: generator <shape> <parameters>" << std::endl;
  std::cout << "  plane <divisions> <length>" << std::endl;
  std::cout << "  box <size> <divisions>" << std::endl;
  std::cout << "  sphere <radius> <slices> <stacks>" << std::endl;
  std::cout << "  cone <radius> <height> <slices> <stacks>" << std::endl;
  std::cout << "  cylinder <radius> <height> <slices> " << std::endl;
  std::cout << "  torus <inner_radius> <outer_radius> <slices> <stacks>"
            << std::endl;
}

std::vector<vec3> selectCommand(const char *args[]) {
  std::vector<vec3> vertices;
  if (strcmp(args[1], "plane") == 0) {
    int divisions = atoi(args[2]);
    std::cerr << "Usage: " << args[0] << " <figure> [parameters] <output_file>"
              << std::endl;
    float length = atof(args[3]);
    vertices = generator::generatePlane(divisions, length);
  } else if (strcmp(args[1], "box") == 0) {
    float size = atof(args[2]);
    int divisions = atoi(args[3]);
    vertices = generator::generateBox(size, divisions);
  } else if (strcmp(args[1], "sphere") == 0) {
    float radius = atof(args[2]);
    int slices = atoi(args[3]);
    int stacks = atoi(args[4]);
    vertices = generator::generateSpere(radius, slices, stacks);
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

void saveTo3DFile(std::string &filename, std::vector<vec3> &vertices) {
  const std::string path = default_folder + filename;
  std::ofstream file(path);

  if (!file.is_open()) {
    std::cerr << "Error: Could not open file " << filename << " for writing."
              << std::endl;
    return;
  }

  for (const auto &vertex : vertices) {
    file << "v " << vertex.x << " " << vertex.y << " " << vertex.z << "\n";
  }

  file.close();
  std::cout << "File saved: " << filename << std::endl;
}

int main(const int argc, const char *argv[]) {
  if (argc < 2) {
    usage();
    return 1;
  }

  // Get the output file name
  std::string outputFile = argv[argc - 1];

  // Generate the vertices based on the selected command
  std::vector<vec3> vertices = selectCommand(argv);

  // Save the vertices to the .3d file
  saveTo3DFile(outputFile, vertices);

  return 0;
}
