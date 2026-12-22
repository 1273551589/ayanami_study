#define UNICODE
#define _UNICODE

#include <graphics.h>
#include <conio.h>
#include <cmath>

const int WINDOW_WIDTH = 900;
const int WINDOW_HEIGHT = 650;
const int ORIGIN_X = 70;
const int ORIGIN_Y = 570;
const double PI = 3.14159265358979323846;

// 将数学坐标转换为屏幕坐标后绘制一个像素。
void putMathPixel(int x, int y, COLORREF color)
{
    putpixel(ORIGIN_X + x, ORIGIN_Y - y, color);
}

// DDA 直线算法。steps 取横、纵坐标增量绝对值中的较大者，
// 因而能自动处理 |k| < 1、|k| >= 1 以及竖直线。
void ddaLine(int x0, int y0, int x1, int y1, COLORREF color)
{
    int dx = x1 - x0;
    int dy = y1 - y0;
    int steps = (std::abs(dx) >= std::abs(dy)) ? std::abs(dx) : std::abs(dy);

    if (steps == 0)
    {
        putMathPixel(x0, y0, color);
        return;
    }

    double x = static_cast<double>(x0);
    double y = static_cast<double>(y0);
    double xIncrement = static_cast<double>(dx) / steps;
    double yIncrement = static_cast<double>(dy) / steps;

    for (int i = 0; i <= steps; ++i)
    {
        putMathPixel(static_cast<int>(std::lround(x)),
                     static_cast<int>(std::lround(y)), color);
        x += xIncrement;
        y += yIncrement;
    }
}

// 角度 DDA 画圆：把圆分成 n 段，再使用上面的 DDA 算法连接相邻点。
void ddaCircle(int n, int centerX, int centerY, int radius, COLORREF color)
{
    if (n < 3 || radius <= 0)
    {
        return;
    }

    double deltaTheta = 2.0 * PI / n;
    int startX = centerX + radius;
    int startY = centerY;

    for (int i = 1; i <= n; ++i)
    {
        double theta = i * deltaTheta;
        int endX = centerX + static_cast<int>(std::lround(radius * std::cos(theta)));
        int endY = centerY + static_cast<int>(std::lround(radius * std::sin(theta)));

        ddaLine(startX, startY, endX, endY, color);
        startX = endX;
        startY = endY;
    }
}

void drawAxes()
{
    ddaLine(0, 0, 780, 0, RGB(90, 90, 90));
    ddaLine(0, 0, 0, 500, RGB(90, 90, 90));

    settextstyle(18, 0, L"Microsoft YaHei");
    settextcolor(RGB(70, 70, 70));
    setbkmode(TRANSPARENT);
    outtextxy(ORIGIN_X + 785, ORIGIN_Y - 12, L"x");
    outtextxy(ORIGIN_X - 8, ORIGIN_Y - 525, L"y");
    outtextxy(ORIGIN_X - 30, ORIGIN_Y + 8, L"O");
}

int main()
{
    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
    setbkcolor(WHITE);
    cleardevice();

    setbkmode(TRANSPARENT);
    settextstyle(28, 0, L"Microsoft YaHei");
    settextcolor(RGB(25, 25, 25));
    outtextxy(235, 25, L"DDA 直线与圆的生成算法");

    drawAxes();

    // 示例 1：k = 0.4，验证 |k| < 1 的情况。
    ddaLine(60, 70, 360, 190, RGB(35, 105, 190));
    settextstyle(18, 0, L"Microsoft YaHei");
    settextcolor(RGB(35, 105, 190));
    outtextxy(ORIGIN_X + 160, ORIGIN_Y - 145, L"DDA 直线：k = 0.4");

    // 示例 2：k = 2.5，验证 |k| >= 1 的情况。
    ddaLine(410, 50, 550, 400, RGB(215, 70, 55));
    settextcolor(RGB(215, 70, 55));
    outtextxy(ORIGIN_X + 420, ORIGIN_Y - 425, L"DDA 直线：k = 2.5");

    // 附加题：将圆分成 120 份，用 DDA 直线连接相邻点。
    ddaCircle(120, 690, 245, 125, RGB(35, 145, 85));
    settextcolor(RGB(35, 145, 85));
    outtextxy(ORIGIN_X + 615, ORIGIN_Y - 395, L"角度 DDA 圆");

    settextstyle(17, 0, L"Microsoft YaHei");
    settextcolor(RGB(90, 90, 90));
    outtextxy(345, 610, L"按任意键退出");

    _getch();
    closegraph();
    return 0;
}
