#include <world/world.h>

World world01;

World::World() {
  isToric_ = true;
  size_ = new Vector2D(100, 100);
}
