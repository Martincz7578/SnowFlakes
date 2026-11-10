#include "snowflake.hpp"

#include <cstdlib>

Snowflake::Snowflake(int maxX, int maxY) {
  x = rand() % maxX;
  y = rand() % maxY;
  symbol = randomSymbol();
  speed = (rand() % 3) + 1;
}

void Snowflake::update(int maxX, int maxY) {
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

int Snowflake::randomSymbol() {
  const char symbols[] = {'*', '+', '.', 'o'};
  return symbols[rand() % 4];
}