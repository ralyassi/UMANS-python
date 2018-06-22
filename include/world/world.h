#ifndef LIB_WORLD_H
#define LIB_WORLD_H

#include <tools/vector2D.h>

class World
{
 public :
  World();
  Vector2D * size_;
  bool isToric_;
};
extern World world01;

#endif //LIB_WORLD_H
