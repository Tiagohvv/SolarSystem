#include "Scene.hpp"

void Scene::render(float time, const Frustum& frustum, bool cullingEnabled, int& rendered, int& culled) {
  root.render(time, frustum, cullingEnabled, rendered, culled);
}

void Scene::update(float time) { root.update(time, glm::mat4(1.0f)); }

void findNamedGroupsRecursive(Group* group,
                               std::vector<Group*>& namedGroups) {
  if (!group->getName().empty()) {
    namedGroups.push_back(group);
  }

  for (auto& child : group->getChildren()) {
    findNamedGroupsRecursive(&child, namedGroups);
  }
}

void Scene::findNamedGroups(std::vector<Group*>& namedGroups) {
  findNamedGroupsRecursive(&root, namedGroups);
}

void Scene::clear() { root.clear(); }
