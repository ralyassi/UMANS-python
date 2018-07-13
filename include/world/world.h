#ifndef LIB_WORLD_H
#define LIB_WORLD_H

#include <tools/vector2D.h>

class World {
 private:
  Vector2D * size_;
  bool isToric_;

 public:
  World();
  inline const Vector2D* getSize() const { return size_; }
};
extern World world01;

#endif //LIB_WORLD_H
