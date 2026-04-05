#ifndef STAR_HIERARCHY_HPP
#define STAR_HIERARCHY_HPP

#include "detail.hpp"
class SceneData;
class Folder;
class EntityData;

class Hierarchy {
  public:
    Hierarchy(Detail *detail);
    void draw(SceneData *scene);
    EntityData *getFocusEntity();

  private:
    Detail *_bindDetail{};
    bool _showAddFolderMenu = false;
    char _searchQuery[256]{};
    int _index = -1;
    Folder *_folder{};
};

#endif // STAR_HIERARCHY_HPP
