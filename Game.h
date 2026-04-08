#pragma once
#include <vector>
#include "Renderer.h"

struct Point { int x, y; };

class Game {
public:
    Renderer rend;
    std::vector<Point> snake;
    Point food;
    int dir;
    int score;
    int w, h;
    bool paused;

    Game(int width = 30, int height = 20);
    void init();
    void spawnFood();
    bool isCollide(Point p);
    void run();
    void saveGame();
    bool loadGame();
};