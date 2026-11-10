#ifndef SNOWFLAKE_HPP
#define SNOWFLAKE_HPP

class Snowflake {
public:
  Snowflake(int maxX, int maxY) {}

  void update(int maxX, int maxY) {
    nextMoveTime++;
    if (nextMoveTime >= speed) {
      y++;
      nextMoveTime = 0;
    }
    if (rand() % 10 < 2) {
      x += (rand() % 3) - 1;
      if (x < 0)
        x = 0;
      if (x >= maxX)
        x = maxX - 1;
    }
    if (y >= maxY) {
      y = 0;
      x = rand() % maxX;
    }
  }

  inline int getX() const { return x; }
  inline int getY() const { return y; }
  inline char getSymbol() const { return symbol; }

private:
  int randomSymbol() {}
  int x, y;
  char symbol;
  int speed = 1;
  int nextMoveTime = 0;
};

#endif // SNOWFLAKE_HPP