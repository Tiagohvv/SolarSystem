#include "Group.hpp"

#include <GL/gl.h>
#include <tinyxml2.h>

#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/quaternion_geometric.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Logger.hpp"
#include "Utils.hpp"
#include "engine/TextureManager.hpp"

static debug::Logger logger;

void Group::render(float time) {
  glPushMatrix();

  glm::mat4 modelMatrix = glm::mat4(1.0f);
  for (const auto& transformation : transformations) {
    modelMatrix = transformation->apply(modelMatrix, time);
  }

  glMultMatrixf(glm::value_ptr(modelMatrix));

  for (Model& model : models) {
    model.render();
  }

  for (Group& group : children) {
    group.render(time);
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
        if (transformation->Attribute("time") != nullptr) {
          float time = transformation->FloatAttribute("time");
          bool align = transformation->BoolAttribute("align", false);
          std::vector<glm::vec3> points;

          for (tinyxml2::XMLElement* point =
                   transformation->FirstChildElement("point");
               point != nullptr; point = point->NextSiblingElement("point")) {
            float px = point->FloatAttribute("x");
            float py = point->FloatAttribute("y");
            float pz = point->FloatAttribute("z");
            points.push_back(glm::vec3(px, py, pz));
          }

          transformations.push_back(
              std::make_unique<PathTransform>(time, align, points));
        } else {
          float x = transformation->FloatAttribute("x");
          float y = transformation->FloatAttribute("y");
          float z = transformation->FloatAttribute("z");

          transformations.push_back(
              std::make_unique<TranslateTransform>(glm::vec3(x, y, z)));
        }
      } else if (tag == "scale") {
        float x = transformation->FloatAttribute("x", 1.0f);
        float y = transformation->FloatAttribute("y", 1.0f);
        float z = transformation->FloatAttribute("z", 1.0f);

        transformations.push_back(
            std::make_unique<ScaleTransform>(glm::vec3(x, y, z)));
      } else if (tag == "rotate") {
        float angle = transformation->FloatAttribute("angle");
        float time = transformation->FloatAttribute("time");
        float x = transformation->FloatAttribute("x");
        float y = transformation->FloatAttribute("y");
        float z = transformation->FloatAttribute("z");

        transformations.push_back(std::make_unique<RotateTransform>(
            angle, time, glm::vec3(x, y, z)));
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

      std::optional<std::filesystem::path> filePathOpt =
          Utils::findFileInAssets(filename);

      if (!filePathOpt.has_value()) {
        logger.error("Failed to find model file: " + filename + " in assets.");
      } else {
        std::optional<Model> loadedModel =
            loadModel(filename, filePathOpt.value());
        if (loadedModel.has_value()) {
          // Texture
          tinyxml2::XMLElement* textureElement =
              modelElement->FirstChildElement("texture");
          if (textureElement != nullptr) {
            std::string texFile = textureElement->Attribute("file");
            std::optional<std::filesystem::path> texPathOpt =
                Utils::findFileInAssets(texFile);

            if (texPathOpt.has_value()) {
              uint32_t texID =
                  TextureManager::loadTexture(texPathOpt.value().string());
              loadedModel.value().setTexture(texID);
            } else {
              logger.error("Failed to find texture file: " + texFile +
                           " in assets.");
            }
          }

          // Color
          tinyxml2::XMLElement* colorElement =
              modelElement->FirstChildElement("color");
          if (colorElement != nullptr) {
            // Material material;
            tinyxml2::XMLElement* diffuse =
                colorElement->FirstChildElement("diffuse");
            if (diffuse) {
              float r = diffuse->FloatAttribute("R", 200.0f) / 255.0f;
              float g = diffuse->FloatAttribute("G", 200.0f) / 255.0f;
              float b = diffuse->FloatAttribute("B", 200.0f) / 255.0f;
              // Store diffuse: glm::vec4(r, g, b, 1.0f)
            }
            tinyxml2::XMLElement* ambient =
                colorElement->FirstChildElement("ambient");
            if (ambient) {
              float r = ambient->FloatAttribute("R", 50.0f) / 255.0f;
              float g = ambient->FloatAttribute("G", 50.0f) / 255.0f;
              float b = ambient->FloatAttribute("B", 50.0f) / 255.0f;
              // Store ambient: glm::vec4(r, g, b, 1.0f)
            }
            tinyxml2::XMLElement* specular =
                colorElement->FirstChildElement("specular");
            if (specular) {
              float r = specular->FloatAttribute("R", 0.0f) / 255.0f;
              float g = specular->FloatAttribute("G", 0.0f) / 255.0f;
              float b = specular->FloatAttribute("B", 0.0f) / 255.0f;
              // Store specular: glm::vec4(r, g, b, 1.0f)
            }
            tinyxml2::XMLElement* emissive =
                colorElement->FirstChildElement("emissive");
            if (emissive) {
              float r = emissive->FloatAttribute("R", 0.0f) / 255.0f;
              float g = emissive->FloatAttribute("G", 0.0f) / 255.0f;
              float b = emissive->FloatAttribute("B", 0.0f) / 255.0f;
              // Store emissive: glm::vec4(r, g, b, 1.0f)
            }
            tinyxml2::XMLElement* shininess =
                colorElement->FirstChildElement("shininess");
            if (shininess) {
              float s = shininess->FloatAttribute("value", 0.0f);
              // Store shininess: s
            }
            // loadedModel.value().setMaterial(material);
          }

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
