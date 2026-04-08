#include "Renderer.h"
#include <windows.h>
#include <iostream>
using namespace std;

Renderer::Renderer(int w, int h) : width(w), height(h) {
    buffer = new char*[height];
    for (int y = 0; y < height; y++) {
        buffer[y] = new char[width + 1];
        memset(buffer[y], ' ', width);
        buffer[y][width] = '\0';
    }
}

Renderer::~Renderer() {
    for (int y = 0; y < height; y++) delete[] buffer[y];
    delete[] buffer;
}

void Renderer::clear() {
    for (int y = 0; y < height; y++) {
        memset(buffer[y], ' ', width);
    }
}

void Renderer::draw(int x, int y, char c) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        buffer[y][x] = c;
    }
}

void Renderer::drawBorder() {
    for (int x = 0; x < width; x++) {
        draw(x, 0, '#');
        draw(x, height - 1, '#');
    }
    for (int y = 0; y < height; y++) {
        draw(0, y, '#');
        draw(width - 1, y, '#');
    }
}

void Renderer::present() {
    COORD pos = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    for (int y = 0; y < height; y++) {
        cout << buffer[y] << '\n';
    }
    cout << flush;
}