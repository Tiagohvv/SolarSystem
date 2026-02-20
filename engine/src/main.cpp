#include <iostream>
#include <string>

#include "Logger.hpp"
#include "engine/Engine.hpp"

static debug::Logger logger;

int main(const int argc, const char* argv[]) {
  // Engine engine;
  Engine engine;
  // engine.initialize();

  if (argc == 1) {
    logger.info("Loading default empty scene.");
    if (!engine.initializeEmptyScene()) {
      return -1;
    }
  } else {
    logger.info("Loading scene from file: " + std::string(argv[1]) + ".");
    if (!engine.initializeFromFile(argv[1])) {
      return -1;
    }
  }

  engine.run();

  return 0;
}
