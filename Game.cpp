#include "Game.h"
#include "Input.h"
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <stdio.h>
#include <fstream>

Game::Game(int width, int height) 
    : rend(width, height), w(width), h(height) {
}

void Game::init() {
    srand(time(0));
    dir = 1; // right
    score = 0;
    paused = false;

    snake.push_back({w/2, h/2});
    snake.push_back({w/2-1, h/2});
    snake.push_back({w/2-2, h/2});

    spawnFood();
}

void Game::spawnFood() {
    food.x = rand()%(w-2)+1;
    food.y = rand()%(h-2)+1;
    for (auto& p : snake) {
        if (p.x == food.x && p.y == food.y) {
            spawnFood();
            return;
        }
    }
}

bool Game::isCollide(Point p) {
    if (p.x <= 0 || p.x >= w-1 || p.y <= 0 || p.y >= h-1) return true;
    for (auto& p2 : snake) if (p.x == p2.x && p.y == p2.y) return true;
    return false;
}

void Game::run() {
    while (true) {
        rend.clear();          // 清除上一帧
        rend.drawBorder();

        // 画蛇
        for (auto& p : snake) rend.draw(p.x, p.y, 'O');
        // 画食物
        rend.draw(food.x, food.y, '*');

        // 显示
        rend.present();

        // 显示分数
        printf("Score: %d", score);
        if (paused) {
            printf("\nPaused. Press P to continue. Press S to save game.");
        }
        else{
            printf("                                                         ");
        }
        printf("\n");
        Sleep(200);

        // 输入
        int input = Input::getDir();
        if (input >= 0 && input <= 3) {
            if (!paused && (input % 2) != (dir % 2)) dir = input;
        } else if (input > 0) {
            char k = (char)input;
            if (k == 'p' || k == 'P') {
                paused = !paused;
            }
            if (k == 's' || k == 'S') {
                saveGame();
                printf("Game saved!\n");
            }
        }

        if (!paused) {
            printf("                                                         ");
            // 新头
            Point head = snake[0];
            switch(dir) {
                case 0: head.y--; break;
                case 1: head.x++; break;
                case 2: head.y++; break;
                case 3: head.x--; break;
            }

            // 碰撞
            if (isCollide(head)) {
                system("cls");
                printf("Game Over! Score: %d\n", score);
                system("pause>nul");
                return;
            }

            // 加入新头
            snake.insert(snake.begin(), head);

            // 吃食物
            bool eat = (head.x == food.x && head.y == food.y);
            if (eat) {
                score += 10;
                spawnFood();
            } else {
                snake.pop_back(); 
            }
        }
    }
}

void Game::saveGame() {
    std::ofstream file("save.txt");
    file << w << " " << h << "\n";
    file << dir << "\n";
    file << score << "\n";
    file << food.x << " " << food.y << "\n";
    file << snake.size() << "\n";
    for (auto& p : snake) {
        file << p.x << " " << p.y << "\n";
    }
}

bool Game::loadGame() {
    std::ifstream file("save.txt");
    if (!file) return false;
    file >> w >> h;
    file >> dir;
    file >> score;
    file >> food.x >> food.y;
    int size;
    file >> size;
    snake.clear();
    for (int i = 0; i < size; i++) {
        Point p;
        file >> p.x >> p.y;
        snake.push_back(p);
    }
    return true;
}