#include <GL/glew.h>
#include "Group.hpp"
#include <tinyxml2.h>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/quaternion_geometric.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>
#include <string>

#include "Logger.hpp"
#include "Utils.hpp"
#include "engine/TextureManager.hpp"
#include "engine/ModelManager.hpp"

static debug::Logger logger;

void Group::render(float time, const Frustum& frustum, bool cullingEnabled, int& rendered, int& culled) {
  glPushMatrix();

  glm::mat4 localMatrix = glm::mat4(1.0f);
  for (const auto& transformation : transformations) {
    localMatrix = transformation->apply(localMatrix, time);
  }

  glMultMatrixf(glm::value_ptr(localMatrix));

  for (Model& model : models) {
    if (cullingEnabled) {
      glm::vec3 minB = model.getMinBound();
      glm::vec3 maxB = model.getMaxBound();

      // Transform local bounding box to world space and compute its axis-aligned bounding box (AABB)
      glm::vec3 localCorners[8] = {
        minB,
        glm::vec3(minB.x, minB.y, maxB.z),
        glm::vec3(minB.x, maxB.y, minB.z),
        glm::vec3(minB.x, maxB.y, maxB.z),
        glm::vec3(maxB.x, minB.y, minB.z),
        glm::vec3(maxB.x, minB.y, maxB.z),
        glm::vec3(maxB.x, maxB.y, minB.z),
        maxB
      };

      glm::vec3 worldMin(1e9f);
      glm::vec3 worldMax(-1e9f);
      for (int i = 0; i < 8; i++) {
        glm::vec3 worldCorner = glm::vec3(globalMatrix * glm::vec4(localCorners[i], 1.0f));
        worldMin = glm::min(worldMin, worldCorner);
        worldMax = glm::max(worldMax, worldCorner);
      }

      if (frustum.isBoxInside(worldMin, worldMax)) {
        model.render();
        rendered++;
      } else {
        culled++;
      }
    } else {
      model.render();
      rendered++;
    }
  }

  for (Group& group : children) {
    group.render(time, frustum, cullingEnabled, rendered, culled);
  }
  glPopMatrix();
}

void Group::update(float time, const glm::mat4& parentMatrix) {
  glm::mat4 localMatrix = glm::mat4(1.0f);
  for (const auto& transformation : transformations) {
    localMatrix = transformation->apply(localMatrix, time);
  }

  globalMatrix = parentMatrix * localMatrix;

  for (Group& group : children) {
    group.update(time, globalMatrix);
  }
}

Group::Group(tinyxml2::XMLElement* element) {
  const char* nameAttr = element->Attribute("name");
  if (nameAttr) {
    this->name = nameAttr;
  }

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
        Model loadedModel =
            ModelManager::getModel(filename, filePathOpt.value());
        if (loadedModel.getVertexCount() > 0) {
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
              loadedModel.setTexture(texID);
              std::string ext = texPathOpt.value().extension().string();
              std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
              if (ext == ".png") {
                loadedModel.setTransparent(true);
              }
            } else {
              logger.error("Failed to find texture file: " + texFile +
                           " in assets.");
            }
          }

          // Color
          tinyxml2::XMLElement* colorElement =
              modelElement->FirstChildElement("color");
          if (colorElement != nullptr) {
            Material material;
            tinyxml2::XMLElement* diffuse =
                colorElement->FirstChildElement("diffuse");
            if (diffuse) {
              material.diffuse.r = diffuse->FloatAttribute("R", 200.0f) / 255.0f;
              material.diffuse.g = diffuse->FloatAttribute("G", 200.0f) / 255.0f;
              material.diffuse.b = diffuse->FloatAttribute("B", 200.0f) / 255.0f;
            }
            tinyxml2::XMLElement* ambient =
                colorElement->FirstChildElement("ambient");
            if (ambient) {
              material.ambient.r = ambient->FloatAttribute("R", 50.0f) / 255.0f;
              material.ambient.g = ambient->FloatAttribute("G", 50.0f) / 255.0f;
              material.ambient.b = ambient->FloatAttribute("B", 50.0f) / 255.0f;
            }
            tinyxml2::XMLElement* specular =
                colorElement->FirstChildElement("specular");
            if (specular) {
              material.specular.r = specular->FloatAttribute("R", 0.0f) / 255.0f;
              material.specular.g = specular->FloatAttribute("G", 0.0f) / 255.0f;
              material.specular.b = specular->FloatAttribute("B", 0.0f) / 255.0f;
            }
            tinyxml2::XMLElement* emissive =
                colorElement->FirstChildElement("emissive");
            if (emissive) {
              material.emissive.r = emissive->FloatAttribute("R", 0.0f) / 255.0f;
              material.emissive.g = emissive->FloatAttribute("G", 0.0f) / 255.0f;
              material.emissive.b = emissive->FloatAttribute("B", 0.0f) / 255.0f;
            }
            tinyxml2::XMLElement* shininess =
                colorElement->FirstChildElement("shininess");
            if (shininess) {
              material.shininess = shininess->FloatAttribute("value", 0.0f);
            }
            loadedModel.setMaterial(material);
          }

          models.push_back(loadedModel);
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
