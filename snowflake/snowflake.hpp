#ifndef SNOWFLAKE_HPP
#define SNOWFLAKE_HPP

class Snowflake {
public:
  Snowflake(int maxX, int maxY);

  void update(int maxX, int maxY);

  inline int getX() const { return x; }
  inline int getY() const { return y; }
  inline char getSymbol() const { return symbol; }

private:
  int randomSymbol();
  int x, y;
  char symbol;
  int speed = 1;
  int nextMoveTime = 0;
};

#endif // SNOWFLAKE_HPP
