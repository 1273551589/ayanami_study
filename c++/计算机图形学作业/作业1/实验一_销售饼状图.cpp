#define UNICODE
#define _UNICODE

#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <stdio.h>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int CENTER_X = 300;
const int CENTER_Y = 300;
const int RADIUS = 160;
const int ITEM_COUNT = 6;
const double PI = 3.14159265358979323846;

struct PieItem
{
    const wchar_t* name;
    int percent;
    COLORREF color;
};

double degreeToRadian(double degree)
{
    return degree * PI / 180.0;
}

void drawTitle()
{
    settextstyle(28, 0, L"Microsoft YaHei");
    settextcolor(RGB(30, 30, 30));
    outtextxy(205, 35, L"某公司上半年产品销售状况");
}

void drawPieChart(const PieItem items[])
{
    double startAngle = 0.0;

    for (int i = 0; i < ITEM_COUNT; i++)
    {
        double endAngle = startAngle + items[i].percent * 3.6;

        setlinecolor(WHITE);
        setfillcolor(items[i].color);
        solidpie(
            CENTER_X - RADIUS,
            CENTER_Y - RADIUS,
            CENTER_X + RADIUS,
            CENTER_Y + RADIUS,
            degreeToRadian(startAngle),
            degreeToRadian(endAngle)
        );

        double middleAngle = degreeToRadian((startAngle + endAngle) / 2.0);
        int textX = CENTER_X + (int)(cos(middleAngle) * (RADIUS * 0.62)) - 24;
        int textY = CENTER_Y - (int)(sin(middleAngle) * (RADIUS * 0.62)) - 10;

        wchar_t percentText[16];
        swprintf_s(percentText, L"%d%%", items[i].percent);
        setbkmode(TRANSPARENT);
        settextstyle(20, 0, L"Microsoft YaHei");
        settextcolor(WHITE);
        outtextxy(textX, textY, percentText);

        startAngle = endAngle;
    }

    setlinecolor(RGB(60, 60, 60));
    circle(CENTER_X, CENTER_Y, RADIUS);
}

void drawLegend(const PieItem items[])
{
    int left = 540;
    int top = 185;
    int boxSize = 22;
    int rowHeight = 48;

    settextstyle(20, 0, L"Microsoft YaHei");
    settextcolor(RGB(30, 30, 30));
    outtextxy(left, top - 45, L"图例");

    for (int i = 0; i < ITEM_COUNT; i++)
    {
        int y = top + i * rowHeight;

        setlinecolor(RGB(80, 80, 80));
        setfillcolor(items[i].color);
        fillrectangle(left, y, left + boxSize, y + boxSize);

        wchar_t legendText[64];
        swprintf_s(legendText, L"%s  %d%%", items[i].name, items[i].percent);
        setbkmode(TRANSPARENT);
        settextcolor(RGB(30, 30, 30));
        outtextxy(left + 38, y - 2, legendText);
    }
}

int main()
{
    PieItem items[ITEM_COUNT] = {
        { L"计算机", 50, RGB(64, 113, 191) },
        { L"打印机", 20, RGB(226, 92, 68) },
        { L"绘图机", 10, RGB(91, 157, 92) },
        { L"图形扫描仪", 5, RGB(242, 183, 65) },
        { L"打印纸", 10, RGB(130, 92, 170) },
        { L"硬盘", 5, RGB(69, 170, 190) }
    };

    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
    setbkcolor(WHITE);
    cleardevice();

    drawTitle();
    drawPieChart(items);
    drawLegend(items);

    settextstyle(18, 0, L"Microsoft YaHei");
    settextcolor(RGB(90, 90, 90));
    outtextxy(260, 545, L"按任意键退出");

    _getch();
    closegraph();

    return 0;
}
