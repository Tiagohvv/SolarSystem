#include "Group.hpp"

#include <GL/gl.h>
#include <tinyxml2.h>

#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/quaternion_geometric.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Logger.hpp"

static debug::Logger logger;

void Group::applyTranslation() {
  glm::mat4 modelMatrix = glm::mat4(1.0f);

  modelMatrix = glm::translate(modelMatrix, translation);

  if (rotationAngle != 0.0f && glm::length(rotation) > 0) {
    modelMatrix = glm::rotate(modelMatrix, glm::radians(rotationAngle),
                              glm::vec3(rotation.x, rotation.y, rotation.z));
  }

  modelMatrix = glm::scale(modelMatrix, scale);

  glMultMatrixf(glm::value_ptr(modelMatrix));
}

void Group::render() {
  glPushMatrix();
  applyTranslation();
  for (Model& model : models) {
    model.render();
  }

  for (Group& group : children) {
    group.render();
  }
  glPopMatrix();
}

Group::Group(tinyxml2::XMLElement* element) {
  tinyxml2::XMLElement* transformElement =
      element->FirstChildElement("transform");
  if (transformElement != nullptr) {
    tinyxml2::XMLElement* transformation =
        transformElement->FirstChildElement();
    while (transformation != nullptr) {
      std::string tag = transformation->Value();

      if (tag == "translate") {
        float x = transformation->FloatAttribute("x");
        float y = transformation->FloatAttribute("y");
        float z = transformation->FloatAttribute("z");
        translation = glm::vec3(x, y, z);
      } else if (tag == "scale") {
        float x = transformation->FloatAttribute("x");
        float y = transformation->FloatAttribute("y");
        float z = transformation->FloatAttribute("z");
        scale = glm::vec3(x, y, z);
      } else if (tag == "rotate") {
        float angle = transformation->FloatAttribute("angle");
        float x = transformation->FloatAttribute("x");
        float y = transformation->FloatAttribute("y");
        float z = transformation->FloatAttribute("z");
        rotation = glm::vec3(x, y, z);
        rotationAngle = angle;
      }

      transformation = transformation->NextSiblingElement();
    }
  }

  tinyxml2::XMLElement* modelsElement = element->FirstChildElement("models");
  if (modelsElement != nullptr) {
    tinyxml2::XMLElement* modelElement =
        modelsElement->FirstChildElement("model");
    while (modelElement != nullptr) {
      std::string filename = modelElement->Attribute("file");
      if (filename.size() >= 4 &&
          filename.substr(filename.size() - 4) == ".obj") {
        std::optional<Model> loadedModel = loadModel(filename);
        if (loadedModel.has_value()) {
          loadedModel.value().uploadModeltoGPU();
          addModel(loadedModel.value());
        } else {
          logger.error("Failed to load model from file: " + filename + ".");
        }
      } else {
        std::optional<Model> loadedModel = loadModel(filename);
        if (loadedModel.has_value()) {
          loadedModel.value().uploadModeltoGPU();
          addModel(loadedModel.value());
        } else {
          logger.error("Failed to load model from file: " + filename + ".");
        }
      }
      modelElement = modelElement->NextSiblingElement("model");
    }
  }

  tinyxml2::XMLElement* groupElement = element->FirstChildElement("group");
  while (groupElement != nullptr) {
    addChild(Group(groupElement));
    groupElement = groupElement->NextSiblingElement("group");
  }
}

void Group::clear() {
  models.clear();
  children.clear();
}
