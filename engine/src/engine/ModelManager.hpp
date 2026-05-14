#pragma once

#include <string>
#include <map>
#include <memory>
#include "scene/Model.hpp"

class ModelManager {
 private:
  static std::map<std::string, Model> models;

 public:
  static Model getModel(const std::string& name, const std::string& filename);
  static void clear();
};
