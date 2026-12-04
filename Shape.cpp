
#include "Shape.h"

#include <cmath>
#include <iostream>

using namespace std;

const double EPS = 1e-9;

// 两个小数是否近似相等
static bool equalDouble(double x, double y)
{
    return fabs(x - y) < EPS;
}

// 三个数里最大的
static double maxOf(double x, double y, double z)
{
    double m = x;
    if (y > m) m = y;
    if (z > m) m = z;
    return m;
}

// ----------------------------------------------------------------------------
// 抽象基类
// ----------------------------------------------------------------------------

//【实验三】派生类构造时会先调用基类构造函数（所以这里要传图形名称）
Shape::Shape(const string& n) : name(n)
{
}

//【实验四】虚析构函数：delete 基类指针时，析构顺序是"派生类 → 基类"
Shape::~Shape()
{
}

// ----------------------------------------------------------------------------
// 正方形
// ----------------------------------------------------------------------------

Square::Square(double sideValue) : Shape("正方形"), side(sideValue)
{
}

double Square::area() const
{
    return side * side;
}

double Square::perimeter() const
{
    return 4.0 * side;
}

void Square::show() const
{
    cout << "正方形（边长 = " << side << "）";
}

// ----------------------------------------------------------------------------
// 长方形
// ----------------------------------------------------------------------------

Rectangle::Rectangle(double widthValue, double heightValue)
    : Shape("长方形"), width(widthValue), height(heightValue)
{
}

double Rectangle::area() const
{
    return width * height;
}

double Rectangle::perimeter() const
{
    return 2.0 * (width + height);
}

void Rectangle::show() const
{
    cout << "长方形（宽 = " << width << "，高 = " << height << "）";
}

// ----------------------------------------------------------------------------
// 圆形
// ----------------------------------------------------------------------------

Circle::Circle(double radiusValue) : Shape("圆形"), radius(radiusValue)
{
}

double Circle::area() const
{
    return PI * radius * radius;
}

double Circle::perimeter() const
{
    return 2.0 * PI * radius;
}

void Circle::show() const
{
    cout << "圆形（半径 = " << radius << "）";
}

// ----------------------------------------------------------------------------
// 三角形（这里保留了实验一的合法性验证和类型判断）
// ----------------------------------------------------------------------------

//【实验一】带参构造函数：三条边不合法就退回默认的 3、4、5
Triangle::Triangle(double a, double b, double c)
    : Shape("三角形"), sideA(a), sideB(b), sideC(c)
{
    // 三条边不合法就退回到默认的 3、4、5，保证对象始终是一个三角形
    if (!isValid())
    {
        sideA = 3.0;
        sideB = 4.0;
        sideC = 5.0;
    }
}

// 任意两边之和大于第三边
//【实验一】合法性验证：任意两边之和大于第三边
bool Triangle::isValid() const
{
    return sideA > 0.0 && sideB > 0.0 && sideC > 0.0 &&
           sideA + sideB > sideC &&
           sideA + sideC > sideB &&
           sideB + sideC > sideA;
}

double Triangle::perimeter() const
{
    return sideA + sideB + sideC;
}

// 海伦公式
//【实验一】三角形面积：海伦公式
double Triangle::area() const
{
    double s = perimeter() / 2.0;
    double value = s * (s - sideA) * (s - sideB) * (s - sideC);
    if (value < 0.0)
    {
        value = 0.0;
    }
    return sqrt(value);
}

// 勾股定理：最长边的平方 = 另外两边的平方和
//【实验一】判断直角三角形：勾股定理（最长边的平方 = 另两边平方和）
bool Triangle::isRight() const
{
    double longest = maxOf(sideA, sideB, sideC);
    double sum = sideA * sideA + sideB * sideB + sideC * sideC;
    return equalDouble(2.0 * longest * longest, sum);
}

//【实验一】判断三角形类型：等边 / 等腰 / 一般
string Triangle::typeName() const
{
    if (equalDouble(sideA, sideB) && equalDouble(sideB, sideC))
    {
        return "等边三角形";
    }
    if (equalDouble(sideA, sideB) || equalDouble(sideB, sideC) || equalDouble(sideA, sideC))
    {
        return "等腰三角形";
    }
    return "一般三角形";
}

void Triangle::show() const
{
    cout << "三角形（三条边 = " << sideA << "、" << sideB << "、" << sideC
         << "，" << typeName();
    if (isRight())
    {
        cout << "，直角三角形";
    }
    cout << "）";
}

// ----------------------------------------------------------------------------
// 梯形（等腰梯形）
// ----------------------------------------------------------------------------

Trapezoid::Trapezoid(double topValue, double bottomValue, double heightValue)
    : Shape("梯形"), top(topValue), bottom(bottomValue), height(heightValue)
{
}

double Trapezoid::area() const
{
    return (top + bottom) * height / 2.0;
}

double Trapezoid::perimeter() const
{
    double half = (bottom - top) / 2.0;                  // 底边差的一半
    double waist = sqrt(half * half + height * height);  // 腰长
    return top + bottom + 2.0 * waist;
}

void Trapezoid::show() const
{
    cout << "梯形（上底 = " << top << "，下底 = " << bottom << "，高 = " << height << "）";
}
