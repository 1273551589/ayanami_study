#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;

const double PI = 3.141592653589793;
const int WIDTH = 77;
const int HEIGHT = 31;

struct Point {
    double x, y;
};

struct Matrix {
    double a[3][3];
};


Point original[5] = {{0, 0}, {10, 30}, {20, 0}, {5, 15}, {15, 15}};
char pointName[5] = {'A', 'B', 'C', 'D', 'E'};

Matrix multiply(Matrix m1, Matrix m2) {
    Matrix result = {};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                result.a[i][j] += m1.a[i][k] * m2.a[k][j];
            }
        }
    }
    return result;
}

Point changePoint(Point p, Matrix m) {
    Point q;
    q.x = p.x * m.a[0][0] + p.y * m.a[1][0] + m.a[2][0];
    q.y = p.x * m.a[0][1] + p.y * m.a[1][1] + m.a[2][1];
    return q;
}

Matrix move(double dx, double dy) {
    Matrix m = {{{1, 0, 0}, {0, 1, 0}, {dx, dy, 1}}};
    return m;
}

Matrix zoom(double n) {
    Matrix m = {{{n, 0, 0}, {0, n, 0}, {0, 0, 1}}};
    return m;
}

Matrix turn(double degree) {
    double r = degree * PI / 180.0;
    Matrix m = {{{cos(r), sin(r), 0}, {-sin(r), cos(r), 0}, {0, 0, 1}}};
    return m;
}

Matrix shearX(double degree) {
    double k = tan(degree * PI / 180.0);
    Matrix m = {{{1, 0, 0}, {k, 1, 0}, {0, 0, 1}}};
    return m;
}

Matrix getMatrix(int step) {
    switch (step) {
        case 0: return turn(75);
        case 1: return move(52, 60);
        case 2: return zoom(2);
        case 3: return zoom(0.5);
        case 4: return shearX(15);
        default:
            return multiply(multiply(move(-10, -15), turn(90)), move(10, 15));
    }
}

string getTitle(int step) {
    switch (step) {
        case 0: return "绕原点逆时针旋转75度";
        case 1: return "平移：x方向52，y方向60";
        case 2: return "放大2倍";
        case 3: return "缩小为0.5倍";
        case 4: return "沿X方向错切15度";
        default: return "绕(10,15)逆时针旋转90度（附加题）";
    }
}

struct ScreenPoint {
    int x, y;
};

// 终端字符通常比宽度高，所以 y 方向的比例除以2
ScreenPoint toScreen(Point p, double centerX, double centerY, double scale) {
    ScreenPoint q;
    q.x = static_cast<int>(round(WIDTH / 2.0 + (p.x - centerX) * scale));
    q.y = static_cast<int>(round(HEIGHT / 2.0 - (p.y - centerY) * scale / 2));
    return q;
}

void put(char picture[HEIGHT][WIDTH], int x, int y, char mark) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    char &place = picture[y][x];
    if ((place == '.' && mark == '#') || (place == '#' && mark == '.'))
        place = '*';  // 原图和变换后的线重合
    else if (place != '*')
        place = mark;
}

// 整数画线算法
void drawLine(char picture[HEIGHT][WIDTH], ScreenPoint a, ScreenPoint b, char mark) {
    int dx = abs(b.x - a.x), dy = abs(b.y - a.y);
    int stepX = a.x < b.x ? 1 : -1;
    int stepY = a.y < b.y ? 1 : -1;
    int error = dx - dy;
    while (true) {
        put(picture, a.x, a.y, mark);
        if (a.x == b.x && a.y == b.y) break;
        int twiceError = 2 * error;
        if (twiceError > -dy) { error -= dy; a.x += stepX; }
        if (twiceError < dx) { error += dx; a.y += stepY; }
    }
}

void drawShape(char picture[HEIGHT][WIDTH], Point points[5],
               double centerX, double centerY, double scale, char mark) {
    ScreenPoint p[5];
    for (int i = 0; i < 5; i++) p[i] = toScreen(points[i], centerX, centerY, scale);
    drawLine(picture, p[0], p[1], mark);
    drawLine(picture, p[1], p[2], mark);
    drawLine(picture, p[2], p[0], mark);
    drawLine(picture, p[3], p[4], mark);
}

void showStep(int step) {
    Matrix m = getMatrix(step);
    Point changed[5];
    double minX = 0, maxX = 0, minY = 0, maxY = 0;
    for (int i = 0; i < 5; i++) {
        changed[i] = changePoint(original[i], m);
        minX = min(minX, min(original[i].x, changed[i].x));
        maxX = max(maxX, max(original[i].x, changed[i].x));
        minY = min(minY, min(original[i].y, changed[i].y));
        maxY = max(maxY, max(original[i].y, changed[i].y));
    }

    minX -= 5; maxX += 5; minY -= 5; maxY += 5;
    double centerX = (minX + maxX) / 2;
    double centerY = (minY + maxY) / 2;
    double scaleX = (WIDTH - 3.0) / (maxX - minX);
    double scaleY = 2.0 * (HEIGHT - 3.0) / (maxY - minY);
    double scale = min(scaleX, scaleY);

    char picture[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++) picture[y][x] = ' ';

    ScreenPoint origin = toScreen({0, 0}, centerX, centerY, scale);
    for (int x = 0; x < WIDTH; x++) put(picture, x, origin.y, '-');
    for (int y = 0; y < HEIGHT; y++) put(picture, origin.x, y, '|');
    put(picture, origin.x, origin.y, '+');
    drawShape(picture, original, centerX, centerY, scale, '.');
    drawShape(picture, changed, centerX, centerY, scale, '#');

    cout << "\033[2J\033[H";  // 清屏
    cout << "第" << step + 1 << "/6步：" << getTitle(step) << "\n";
    cout << "图例：. 原图    # 变换后    * 重合    + 坐标原点\n";
    cout << '+' << string(WIDTH, '-') << "+\n";
    for (int y = 0; y < HEIGHT; y++) {
        cout << '|';
        for (int x = 0; x < WIDTH; x++) cout << picture[y][x];
        cout << "|\n";
    }
    cout << '+' << string(WIDTH, '-') << "+\n";

    cout << fixed << setprecision(2);
    cout << "点        原坐标             变换后坐标\n";
    for (int i = 0; i < 5; i++) {
        cout << pointName[i] << "      (" << setw(6) << original[i].x << ","
             << setw(6) << original[i].y << ")    (" << setw(7) << changed[i].x
             << "," << setw(7) << changed[i].y << ")\n";
    }
}

int main() {
    for (int step = 0; step < 6; step++) {
        showStep(step);
        if (step < 5) {
            cout << "\n按回车清屏，查看下一项变换..." << flush;
            string input;
            if (!getline(cin, input)) break;
        }
    }
    return 0;
}
