#include <iostream>
#include <string>
#include <cmath>
using namespace std;

class Point
{
private:
    double x, y;

public:

    Point() : x(0), y(0)
    {
        cout << "  [Point] Конструктор по умолчанию (" << x << ", " << y << ")\n";
    }

    Point(double x, double y) : x(x), y(y)
    {
        cout << "  [Point] Конструктор с параметрами (" << x << ", " << y << ")\n";
    }

    Point(const Point &other) : x(other.x), y(other.y)
    {
        cout << "  [Point] Конструктор копирования (" << x << ", " << y << ")\n";
    }

    ~Point()
    {
        cout << "  [Point] Деструктор (" << x << ", " << y << ")\n";
    }

    double getX() const { return x; }
    double getY() const { return y; }

    void print() const
    {
        cout << "Point(" << x << ", " << y << ")";
    }

    double distanceTo(const Point &other) const;
};

double Point::distanceTo(const Point &other) const
{
    return sqrt(pow(x - other.x, 2) + pow(y - other.y, 2));
}

class Shape
{
protected:
    string name;
    Point center;
    Point *tag;

public:

    Shape() : name("Shape"), center(), tag(new Point(0, 0))
    {
        cout << "[Shape] Конструктор по умолчанию\n";
    }

    Shape(const string &n, double cx, double cy)
        : name(n), center(cx, cy), tag(new Point(cx, cy))
    {
        cout << "[Shape] Конструктор с параметрами: " << name << "\n";
    }

    Shape(const Shape &other)
        : name(other.name + "_copy"), center(other.center), tag(new Point(*other.tag))
    {
        cout << "[Shape] Конструктор копирования: " << name << "\n";
    }

    ~Shape()
    {
        cout << "[Shape] Деструктор: " << name << "\n";
        delete tag;
    }

    void describe() const
    {
        cout << "Shape: " << name << ", центр: ";
        center.print();
        cout << "\n";
    }

    string getName() const { return name; }
};

class Circle : public Shape
{
private:
    double radius;

public:

    Circle() : Shape(), radius(1.0)
    {
        cout << "[Circle] Конструктор по умолчанию\n";
    }

    Circle(double cx, double cy, double r)
        : Shape("Circle", cx, cy), radius(r)
    {
        cout << "[Circle] Конструктор с параметрами, r=" << radius << "\n";
    }

    Circle(const Circle &other) : Shape(other), radius(other.radius)
    {
        cout << "[Circle] Конструктор копирования, r=" << radius << "\n";
    }

    ~Circle()
    {
        cout << "[Circle] Деструктор, r=" << radius << "\n";
    }

    void describe() const
    {
        Shape::describe();
        cout << "  -> Circle: радиус=" << radius
             << ", площадь=" << 3.14159 * radius * radius << "\n";
    }

    double area() const { return 3.14159 * radius * radius; }
};

class Rectangle : public Shape
{
protected:
    double width, height;

public:

    Rectangle() : Shape(), width(1), height(1)
    {
        cout << "[Rectangle] Конструктор по умолчанию\n";
    }

    Rectangle(double cx, double cy, double w, double h)
        : Shape("Rectangle", cx, cy), width(w), height(h)
    {
        cout << "[Rectangle] Конструктор с параметрами " << w << "x" << h << "\n";
    }

    Rectangle(const Rectangle &other)
        : Shape(other), width(other.width), height(other.height)
    {
        cout << "[Rectangle] Конструктор копирования\n";
    }

    ~Rectangle()
    {
        cout << "[Rectangle] Деструктор\n";
    }

    void describe() const
    {
        Shape::describe();
        cout << "  -> Rectangle: " << width << "x" << height << "\n";
    }
};

class Square : public Rectangle
{
};

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "\n===== 1. Статические объекты Point =====\n";
    {
        Point p1;
        Point p2(3.0, 4.0);
        Point p3(p2);

        cout << "Расстояние p1-p2: " << p1.distanceTo(p2) << "\n";

    }

    cout << "\n===== 2. Динамические объекты =====\n";
    {
        Point *p = new Point(5.0, 6.0);
        p->print();
        cout << "\n";
        delete p;
    }

    cout << "\n===== 3. Shape: создание и уничтожение =====\n";
    cout << "Порядок конструкторов при Shape(cx, cy):\n";
    cout << "  сначала Point(center) из списка инициализации,\n";
    cout << "  затем Point(tag) внутри конструктора Shape,\n";
    cout << "  затем тело конструктора Shape.\n\n";
    {
        Shape s("demo", 2, 3);
        s.describe();

    }

    cout << "\n===== 4. Circle: порядок вызовов =====\n";
    {
        cout << "-- Создание Circle(1, 2, 5):\n";
        Circle c(1, 2, 5);
        cout << "\n-- Уничтожение (конец блока):\n";
    }

    cout << "\n===== 5. Square — нет своего конструктора/деструктора =====\n";
    cout << "При создании Square вызывается конструктор Rectangle (по умолчанию):\n";
    {
        Square sq;

    }

    cout << "\n===== 6. Переопределение describe() (без virtual) =====\n";
    {
        Circle c(0, 0, 3);
        Shape *ps = new Circle(0, 0, 3);

        cout << "Через объект Circle (c.describe()):\n";
        c.describe();

        cout << "\nЧерез Shape* ? Circle (ps->describe()):\n";
        ps->describe();
        cout << "(Вызвался Shape::describe, а не Circle::describe — нет virtual!)\n";

        delete ps;
    }

    cout << "\n===== 7. Копирование объекта vs указателя =====\n";
    {
        cout << "-- Копирование объект ? объект (независимые копии):\n";
        Circle a(0, 0, 5);
        Circle b = a;
        cout << "a и b — независимые объекты\n";

        cout << "\n-- Копирование указателя ? указатель (один объект!):\n";
        Circle *pa = new Circle(1, 1, 3);
        Circle *pb = pa;
        cout << "pa == pb: " << (pa == pb ? "да (оба указывают на один объект)" : "нет") << "\n";
        delete pa;
        pb = nullptr;
    }

    cout << "\n===== 8. Shape* s = new Shape vs Shape* c = new Circle =====\n";
    {
        Shape *s = new Shape("base", 0, 0);
        Shape *c = new Circle(2, 2, 4);

        cout << "s->describe() (Shape*):\n";
        s->describe();  

        cout << "c->describe() (Shape*, но объект Circle):\n";
        c->describe();

        Circle *cc = static_cast<Circle *>(c);
        if (cc)
            cout << "После каста area=" << cc->area() << "\n";

        delete s;
        delete c;
    }
    

    cout << "\n===== 9. Shape obj = Circle(...) — объектное присваивание =====\n";
    {
        cout << "Shape obj = Circle(1,1,5) — срезка объекта (object slicing):\n";

        Shape obj = Circle(1, 1, 5);
        obj.describe();
    }

    cout << "\n===== Программа завершена =====\n";
    return 0;
}