#ifndef UTILS_HPP
#define UTILS_HPP
namespace Utils {

// template <typename Vector, typename Type>
// bool containsValue(const Vector &values, const Type &value) {
//   for (const auto &item : values) {
//     if (item == value) {
//       return true;
//     }
//   }
//   return false;
// }

// template <typename Vector, typename... TileTypes>
// bool containsValue(const Vector &values, const TileTypes &...tileTypes) {
//   return (containsValue(values, tileTypes) || ...);
// }

// template <typename Vector, typename... TileTypes>
// bool containsAllValues(const Vector &values, const TileTypes &...tileTypes) {
//   return (containsValue(values, tileTypes) && ...);
// }

struct Velocity {
  float x;
  float y;

  Velocity operator+(const Velocity &other) const { return Velocity({x + other.x, y + other.y}); }
  Velocity operator+(const int &other) const { return Velocity({x + other, y + other}); }
  Velocity operator-(const Velocity &other) const { return Velocity({x - other.x, y - other.y}); }
  Velocity operator+=(const Velocity &other) { return Velocity({x += other.x, y += other.y}); }

  void add(int xvel, int yvel) {
    x += xvel;
    y += yvel;
  }
};

struct Position {
  int x;
  int y;

  bool operator==(const Position &other) const {
    return x == other.x && y == other.y;
  }

  bool operator<(const Position &other) const {
    return (x < other.x) || (x == other.x && y < other.y);
  }
  Position operator+(const Position &other) const { return Position({x + other.x, y + other.y}); }
  Position operator-(const Position &other) const { return Position({x - other.x, y - other.y}); }
};

} // namespace Utils
#endif
