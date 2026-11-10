#include <chrono>
#include <ncurses.h>
#include <thread>
#include <vector>

#include "snowflake.hpp"

int main() {
  initscr();
  noecho();
  curs_set(0);
  nodelay(stdscr, TRUE);
  start_color();
  init_pair(1, COLOR_WHITE, COLOR_BLACK);

  int maxX, maxY;
  getmaxyx(stdscr, maxY, maxX);

  std::vector<Snowflake> stars;
  stars.reserve(100);
  for (int i = 0; i < 100; ++i) {
    stars.emplace_back(maxX, maxY);
  }

  while (true) {
    clear();
    attron(COLOR_PAIR(1));
    for (auto &s : stars) {
      mvaddch(s.getY(), s.getX(), s.getSymbol());
      s.update(maxX, maxY);
    }
    attroff(COLOR_PAIR(1));

    refresh();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    if (getch() != ERR)
      break;
  }

  endwin();
  return 0;
}