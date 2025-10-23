#include <iostream>
#include <string>
using namespace std;

class ModelWindow {
private:
    string title;
    int x, y;
    int width, height;
    string color;
    bool isVisible;
    bool hasBorder;

    bool isWithinScreen(int newX, int newY, int newWidth, int newHeight) {
        return (newX >= 0 && newY >= 0 && newX + newWidth <= 1920 && newY + newHeight <= 1080);
    }

public:

    ModelWindow() {
        title = "Default Window";
        x = y = 0;
        width = height = 100;
        color = "white";
        isVisible = true;
        hasBorder = true;
        cout << " Викликано конструктор за замовчуванням\n";
    }

    ModelWindow(string t, int X, int Y, int w, int h, string c, bool vis, bool border) {
        title = t;
        x = X; y = Y;
        width = w; height = h;
        color = c;
        isVisible = vis;
        hasBorder = border;
        cout << " Викликано конструктор із параметрами\n";
    }

    ModelWindow(const ModelWindow& other) {
        title = other.title;
        x = other.x; y = other.y;
        width = other.width; height = other.height;
        color = other.color;
        isVisible = other.isVisible;
        hasBorder = other.hasBorder;
        cout << " Викликано конструктор копіювання\n";
    }

    ~ModelWindow() {
        cout << " Деструктор: об’єкт \"" << title << "\" видалено\n";
    }

    void Init() {
        title = "Window";
        x = y = 0;
        width = height = 100;
        color = "white";
        isVisible = true;
        hasBorder = true;
    }

    void Read() {
        cin.ignore();
        cout << "Title: "; getline(cin, title);
        cout << "X Y: "; cin >> x >> y;
        cout << "Width Height: "; cin >> width >> height;
        cout << "Color: "; cin >> color;
        cout << "Visible (1/0): "; cin >> isVisible;
        cout << "Border (1/0): "; cin >> hasBorder;
    }

    void Display() const {
        cout << title << " at (" << x << "," << y << ") "
            << width << "x" << height << " " << color
            << " Vis:" << isVisible << " Border:" << hasBorder << endl;
    }

    string toString() const {
        return title + "(" + to_string(x) + "," + to_string(y) + ") "
            + to_string(width) + "x" + to_string(height) + " " + color;
    }

    void moveHorizontal(int dx) {
        if (isWithinScreen(x + dx, y, width, height)) x += dx;
        else cout << " Вихід за межі екрана (горизонталь)\n";
    }

    void moveVertical(int dy) {
        if (isWithinScreen(x, y + dy, width, height)) y += dy;
        else cout << " Вихід за межі екрана (вертикаль)\n";
    }

    void resize(int w, int h) {
        if (isWithinScreen(x, y, w, h)) { width = w; height = h; }
        else cout << "Розмір виходить за межі екрана\n";
    }

    void setColor(string c) { color = c; }
    void setVisible(bool v) { isVisible = v; }
    void setBorder(bool b) { hasBorder = b; }
};

int main() {
    setlocale(LC_ALL, "ukr");

    cout << "=== Лабораторна робота №3: Конструктори та деструктори ===\n\n";

    ModelWindow w1;
    w1.Display();

    ModelWindow w2("Main Window", 100, 100, 400, 300, "blue", true, true);
    w2.Display();

    ModelWindow w3 = w2;
    w3.setColor("green");
    w3.moveHorizontal(200);
    w3.Display();

    cout << "\n=== Кінець програми ===\n";
    return 0;
}