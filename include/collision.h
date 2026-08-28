#ifndef COLLISION_H
#define COLLISION_H

enum class CollisionStrategy { CHAINING, DOUBLE_HASHING, CUSTOM_PROBING };

inline const char *strategy_name(CollisionStrategy strategy) {
  switch (strategy) {
  case CollisionStrategy::CHAINING:
    return "Chaining Method";
  case CollisionStrategy::DOUBLE_HASHING:
    return "Double Hashing";
  default:
    return "Custom Probing";
  }
}

#endif // !COLLISION_H
