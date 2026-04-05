#ifndef STAR_DETAIL_HPP
#define STAR_DETAIL_HPP

class EntityData;
class Folder;

enum class Status {
    UNKNOWN,
    ENTITY,
};

class Detail {
  public:
    void draw();
    void setStatus(EntityData *entity);

  private:
    void drawEntity();
    Status status = Status::UNKNOWN;
    EntityData *_entity{};
    bool _showAddComponentMenu = false;
    char _searchQuery[256]{};
    char _entityNameInputBuffer[256]{};
};

#endif // STAR_DETAIL_HPP
