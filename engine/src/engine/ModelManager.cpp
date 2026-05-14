#include "ModelManager.hpp"
#include <iostream>

std::map<std::string, Model> ModelManager::models;

Model ModelManager::getModel(const std::string& name,
                             const std::string& filename) {
  auto it = models.find(filename);
  if (it != models.end()) {
    Model copy = it->second;
    copy.setName(name);
    return copy;
  }

  std::optional<Model> loadedModel = loadModel(name, filename);
  if (loadedModel) {
    loadedModel->uploadModeltoGPU();
    models[filename] = *loadedModel;
    return *loadedModel;
  }

  return Model();
}

void ModelManager::clear() { models.clear(); }
