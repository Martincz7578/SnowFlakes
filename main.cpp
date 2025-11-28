#include <ncurses.h>
#include <cstdlib>
#include <vector>
#include <chrono>
#include <thread>

class Snowflake {
private:
    int randomSymbol() {
        const char symbols[] = { '*', '+', '.', 'o' };
        return symbols[rand() % 4];
    }
public:
    int x, y;
    char symbol;
    int speed = 1;
    int nextMoveTime = 0;

    void update(int maxX, int maxY) {
       nextMoveTime++;
       if (nextMoveTime >= speed) {
           y++;
           nextMoveTime = 0;
       }
        if(rand() % 10 < 2) {
            x += (rand() % 3) - 1;
            if (x < 0) x = 0;
            if (x >= maxX) x = maxX - 1;
        }
        if (y >= maxY) {
            y = 0;
            x = rand() % maxX;
        }
    }

    Snowflake(int maxX, int maxY){
        x = rand() % maxX;
        y = rand() % maxY;
        symbol = randomSymbol();
        speed = (rand() % 3) + 1;
    }
};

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
            mvaddch(s.y, s.x, s.symbol);
            s.update(maxX, maxY);
        }
        attroff(COLOR_PAIR(1));
        
        refresh();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        if (getch() != ERR) break;
    }

    endwin();
    return 0;
}
