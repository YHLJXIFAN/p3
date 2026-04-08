#pragma once
class Renderer {
public:
    int width, height;
    char** buffer;

    Renderer(int w, int h);
    ~Renderer();
    void clear();    // 清空缓冲区（填空格）
    void draw(int x, int y, char c);
    void drawBorder();
    void present();  // 输出到屏幕（双缓冲核心）
    void Score();
};