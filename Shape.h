
#ifndef SHAPE_H
#define SHAPE_H

#include <string>

const double PI = 3.14159;      // 圆周率

// ----------------------------------------------------------------------------
// 抽象基类：多边形（有纯虚函数，不能直接创建对象）
// ----------------------------------------------------------------------------
//【实验三】定义基类 Shape；【实验四】它含纯虚函数，所以是抽象类
class Shape
{
public:
    Shape(const std::string& n);
    virtual ~Shape();                       // 虚析构：用基类指针 delete 时不会漏掉派生类部分

    std::string getName() const { return name; }

    //【实验四】这 4 个函数都写成纯虚函数（= 0）：基类只定接口、不给实现，派生类必须各自实现
    // 纯虚函数，派生类必须自己实现
    virtual double area() const = 0;        // 面积
    virtual double perimeter() const = 0;   // 周长
    virtual void show() const = 0;          // 显示图形信息
    virtual int getType() const = 0;        // 类型编号（保存文件时用）

protected:
    std::string name;
};

// ----------------------------------------------------------------------------
// 正方形
// ----------------------------------------------------------------------------
//【实验三】公有继承：正方形是一种图形（下面 5 个子类写法相同）
class Square : public Shape
{
public:
    Square(double sideValue);
    double area() const;
    double perimeter() const;
    void show() const;
    int getType() const { return 1; }

private:
    double side;
};

// ----------------------------------------------------------------------------
// 长方形
// ----------------------------------------------------------------------------
class Rectangle : public Shape
{
public:
    Rectangle(double widthValue, double heightValue);
    double area() const;
    double perimeter() const;
    void show() const;
    int getType() const { return 2; }

private:
    double width;
    double height;
};

// ----------------------------------------------------------------------------
// 圆形
// ----------------------------------------------------------------------------
class Circle : public Shape
{
public:
    Circle(double radiusValue);
    double area() const;
    double perimeter() const;
    void show() const;
    int getType() const { return 3; }

private:
    double radius;
};

// ----------------------------------------------------------------------------
// 三角形（保留实验一的功能：合法性验证、判断类型）
// ----------------------------------------------------------------------------
//【实验三】三角形也是派生类；【实验一】它保留了合法性验证和类型判断
class Triangle : public Shape
{
public:
    Triangle(double a, double b, double c);

    double area() const;
    double perimeter() const;
    void show() const;
    int getType() const { return 4; }

    // 实验一的功能：这三条边能不能构成三角形
    //【实验一】合法性验证：三条边能不能构成三角形
    bool isValid() const;
    // 是不是直角三角形
    bool isRight() const;
    // 类型名称：等边 / 等腰 / 一般三角形
    //【实验一】判断等腰 / 等边（三角形类型）
    std::string typeName() const;

private:
    double sideA;
    double sideB;
    double sideC;
};

// ----------------------------------------------------------------------------
// 梯形（等腰梯形）
// ----------------------------------------------------------------------------
class Trapezoid : public Shape
{
public:
    Trapezoid(double topValue, double bottomValue, double heightValue);
    double area() const;
    double perimeter() const;
    void show() const;
    int getType() const { return 5; }

private:
    double top;
    double bottom;
    double height;
};

#endif
