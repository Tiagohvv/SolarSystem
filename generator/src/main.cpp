#include <cstring>
#include <fstream>
#include <glm/glm.hpp>
#include <iostream>
#include <vector>

#include "Generator.hpp"

const std::string default_folder = "assets/models/";

void usage() {
  std::cout << "Usage: generator <shape> <parameters> <output_file>" << std::endl;
  std::cout << "  Shapes and parameters:" << std::endl;
  std::cout << "    plane <length> <divisions> <output_file>" << std::endl;
  std::cout << "    box <size> <divisions> <output_file>" << std::endl;
  std::cout << "    sphere <radius> <slices> <stacks> <output_file>" << std::endl;
  std::cout << "    cone <radius> <height> <slices> <stacks> <output_file>"
            << std::endl;
  std::cout << "    cylinder <radius> <height> <slices> <stacks> <output_file>"
            << std::endl;
  std::cout << "    torus <inner_radius> <outer_radius> <slices> <stacks> "
               "<output_file>"
            << std::endl;
  std::cout << "    patch <patch_file> <tessellation> <output_file>"
            << std::endl;
}

bool isNumber(const char* s) {
  char* end;
  strtod(s, &end);
  return *s != '\0' && *end == '\0';
}

void validateArgs(int argc, int expected, const char* shape) {
  if (argc != expected + 2) { // -2 for 'generator' and '<shape>'
    std::cerr << "Error: The command '" << shape << "' expects " << expected
              << " parameters, but received " << (argc - 2) << "." << std::endl;
    std::cerr << "The last parameter must always be the output file name."
              << std::endl;
    usage();
    exit(1);
  }
}

void validateNumeric(const char* arg, const char* name) {
  if (!isNumber(arg)) {
    std::cerr << "Error: The parameter '" << name << "' must be a number, but '"
              << arg << "' was provided." << std::endl;
    exit(1);
  }
}

Model selectCommand(int argc, const char* args[]) {
  Model vertices;
  if (strcmp(args[1], "plane") == 0) {
    validateArgs(argc, 3, "plane");
    validateNumeric(args[2], "length");
    validateNumeric(args[3], "divisions");
    float length = atof(args[2]);
    int divisions = atoi(args[3]);
    vertices = generator::generatePlane(length, divisions);
  } else if (strcmp(args[1], "box") == 0) {
    validateArgs(argc, 3, "box");
    validateNumeric(args[2], "size");
    validateNumeric(args[3], "divisions");
    float size = atof(args[2]);
    int divisions = atoi(args[3]);
    vertices = generator::generateBox(size, divisions);
  } else if (strcmp(args[1], "sphere") == 0) {
    validateArgs(argc, 4, "sphere");
    validateNumeric(args[2], "radius");
    validateNumeric(args[3], "slices");
    validateNumeric(args[4], "stacks");
    float radius = atof(args[2]);
    int slices = atoi(args[3]);
    int stacks = atoi(args[4]);
    vertices = generator::generateSphere(radius, slices, stacks);
  } else if (strcmp(args[1], "cone") == 0) {
    validateArgs(argc, 5, "cone");
    validateNumeric(args[2], "radius");
    validateNumeric(args[3], "height");
    validateNumeric(args[4], "slices");
    validateNumeric(args[5], "stacks");
    float radius = atof(args[2]);
    float height = atof(args[3]);
    int slices = atoi(args[4]);
    int stacks = atoi(args[5]);
    vertices = generator::generateCone(radius, height, slices, stacks);
  } else if (strcmp(args[1], "cylinder") == 0) {
    validateArgs(argc, 5, "cylinder");
    validateNumeric(args[2], "radius");
    validateNumeric(args[3], "height");
    validateNumeric(args[4], "slices");
    validateNumeric(args[5], "stacks");
    float radius = atof(args[2]);
    float height = atof(args[3]);
    int slices = atoi(args[4]);
    int stacks = atoi(args[5]);
    vertices = generator::generateCylinder(radius, height, slices, stacks);
  } else if (strcmp(args[1], "torus") == 0) {
    validateArgs(argc, 5, "torus");
    validateNumeric(args[2], "inner_radius");
    validateNumeric(args[3], "outer_radius");
    validateNumeric(args[4], "slices");
    validateNumeric(args[5], "stacks");
    float innerRadius = atof(args[2]);
    float outerRadius = atof(args[3]);
    int slices = atoi(args[4]);
    int stacks = atoi(args[5]);
    vertices =
        generator::generateTorus(innerRadius, outerRadius, slices, stacks);
  } else if (strcmp(args[1], "patch") == 0) {
    validateArgs(argc, 3, "patch");
    validateNumeric(args[3], "tessellation");
    std::string patchFile = args[2];
    int tessellation = atoi(args[3]);
    vertices = generator::generateBezierSurface(patchFile, tessellation);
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

  for (const auto& v : vertices.vertexes) {
    file << "v " << v.pos.x << " " << v.pos.y << " " << v.pos.z << " "
         << v.normal.x << " " << v.normal.y << " " << v.normal.z << " "
         << v.uv.x << " " << v.uv.y << "\n";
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

  Model vertices = selectCommand(argc, argv);

  std::string outputFile = argv[argc - 1];
  saveTo3DFile(outputFile, vertices);

  return 0;
}
