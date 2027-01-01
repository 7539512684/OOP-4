// 任务三：抽象图形基类 MyShape、三种具体图形、Circle的静态多态与动态多态
#include <iostream>
#include <iomanip>
#include <cmath>
#include <stdexcept>
using namespace std;

const double PI = acos(-1.0);

// 抽象基类：三个对外接口均为纯虚函数，不能创建对象
class MyShape
{
public:
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual void show() const = 0;
    virtual ~MyShape() {}
};

class Circle : public MyShape
{
private:
    double radius;
public:
    Circle() : radius(1.0) {}
    explicit Circle(double r) : radius(r)
    {
        if (radius <= 0.0) throw invalid_argument("Circle: radius must be positive");
    }
    // 重载构造：第二参数为true时，第一参数按直径解释
    Circle(double diameter, bool asDiameter)
        : radius(asDiameter ? diameter / 2.0 : diameter)
    {
        if (radius <= 0.0) throw invalid_argument("Circle: diameter must be positive");
    }
    Circle(const Circle& other) : radius(other.radius) {}
    ~Circle() override {}

    double area() const override { return PI * radius * radius; }
    double perimeter() const override { return 2.0 * PI * radius; }
    void show() const override
    {
        cout << "Circle::show -> radius=" << radius << endl;
    }

    // 赋值运算符：支持连续赋值，返回左值引用
    Circle& operator=(const Circle& other)
    {
        if (this != &other)
        {
            radius = other.radius;
        }
        cout << "[Circle::operator=] radius " << radius << endl;
        return *this;
    }

    // 友元运算符+：半径相加，返回新圆，两个操作数都不变
    friend Circle operator+(const Circle& lhs, const Circle& rhs)
    {
        return Circle(lhs.radius + rhs.radius);
    }

    // 前置++：先加1再返回自身引用
    Circle& operator++()
    {
        radius += 1.0;
        return *this;
    }

    // 后置++：先拷贝旧值，再加1，返回旧值
    Circle operator++(int)
    {
        Circle old = *this;
        radius += 1.0;
        return old;
    }

    // 流插入运算符：像内置类型一样用cout输出圆的信息
    friend ostream& operator<<(ostream& out, const Circle& c)
    {
        out << fixed << setprecision(2)
            << "Circle{r=" << c.radius << ", area=" << c.area()
            << ", perimeter=" << c.perimeter() << "}";
        return out;
    }
};

class Rectangle : public MyShape
{
private:
    double width;
    double height;
public:
    Rectangle(double w, double h) : width(w), height(h)
    {
        if (width <= 0.0 || height <= 0.0)
            throw invalid_argument("Rectangle: width and height must be positive");
    }
    double area() const override { return width * height; }
    double perimeter() const override { return 2.0 * (width + height); }
    void show() const override
    {
        cout << "Rectangle::show -> width=" << width
             << ", height=" << height << endl;
    }
};

class Triangle : public MyShape
{
private:
    double sideA;
    double sideB;
    double sideC;
public:
    Triangle(double a, double b, double c) : sideA(a), sideB(b), sideC(c)
    {
        if (a <= 0.0 || b <= 0.0 || c <= 0.0
            || a + b <= c || a + c <= b || b + c <= a)
            throw invalid_argument("Triangle: sides must be positive "
                                   "and satisfy triangle inequality");
    }
    double area() const override
    {
        double s = (sideA + sideB + sideC) / 2.0;
        return sqrt(s * (s - sideA) * (s - sideB) * (s - sideC));
    }
    double perimeter() const override { return sideA + sideB + sideC; }
    void show() const override
    {
        cout << "Triangle::show -> sides=" << sideA << ", "
             << sideB << ", " << sideC << endl;
    }
};

static_assert(is_abstract<MyShape>::value, "MyShape must be an abstract class");

int main()
{
    cout << fixed << setprecision(2);

    cout << "=== 1. 静态多态：构造函数重载（Circle） ===" << endl;
    Circle c0;
    Circle c1(2.0);
    Circle c2(6.0, true);
    Circle c3(c1);
    cout << "Circle()         -> " << c0 << endl;
    cout << "Circle(2.0)      -> " << c1 << endl;
    cout << "Circle(6.0,true) -> " << c2 << endl;
    cout << "Circle(c1) copy  -> " << c3 << endl;

    cout << "\n=== 2. 静态多态：运算符重载（Circle） ===" << endl;
    Circle left(2.0);
    Circle right(3.0);
    Circle sum = left + right;
    cout << "left + right       -> " << sum << endl;
    Circle before = left++;
    cout << "left++ returns old -> " << before << endl;
    cout << "after left++       -> " << left << endl;
    Circle& ref = ++left;
    cout << "++left             -> " << ref << endl;
    Circle x(1.0), y(2.0), z(3.0);
    x = y = z;
    cout << "after x = y = z    -> x=" << x << ", y=" << y << endl;

    cout << "\n=== 3. 动态多态：虚函数 + 基类指针/引用 ===" << endl;
    cout << "is_abstract<MyShape>::value = " << boolalpha
         << is_abstract<MyShape>::value << endl;
    const MyShape* shapes[3] = {
        new Circle(2.0),
        new Rectangle(4.0, 3.0),
        new Triangle(3.0, 4.0, 5.0)
    };
    for (int i = 0; i < 3; ++i)
    {
        cout << "shape[" << i << "] area=" << shapes[i]->area()
             << ", perimeter=" << shapes[i]->perimeter() << " | info: ";
        shapes[i]->show();
    }
    const MyShape& baseRef = *shapes[1];
    cout << "via MyShape& info: ";
    baseRef.show();
    for (int i = 0; i < 3; ++i)
    {
        delete shapes[i];
    }
    return 0;
}
