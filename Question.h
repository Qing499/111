
#ifndef QUESTION_H
#define QUESTION_H

#include "Shape.h"

//【实验二】题目类：把"图形"和"用户的答案、得分"组合在一起
class Question
{
public:
    // 创建一道题：传入题号、图形对象（由题目接管，析构时释放）、
    // 以及图形的类型和参数（保存文件时要用）
    Question(int number, Shape* shape, int type, double p1, double p2, double p3);
    //【实验一】析构函数：释放图形对象，避免内存泄漏
    ~Question();                            // 释放图形对象

    int getNumber() const { return number; }
    Shape* getShape() const { return shape; }

    int getType() const { return shapeType; }
    double getP1() const { return p1; }
    double getP2() const { return p2; }
    double getP3() const { return p3; }

    // 用户的答案
    void setUserAnswer(double area, double perimeter);
    void resetAnswer();                     // 清掉答题记录
    double getUserArea() const { return userArea; }
    double getUserPerimeter() const { return userPerimeter; }
    double getScore() const { return score; }
    bool isAnswered() const { return answered; }

    // 正确答案（通过基类指针调用虚函数）
    double correctArea() const;
    double correctPerimeter() const;

    // 判分：面积 5 分、周长 5 分，共 10 分
    //【实验二】判分：面积 5 分 + 周长 5 分
    double judge();

    void show() const;                      // 只显示题目
    void showDetail() const;                // 显示题目、答案和得分

private:
    int number;                             // 题号
    //【实验二】组合关系：题目里"有一个"图形；【实验四】用基类指针才能多态
    Shape* shape;                           // 组合关系：题目里的图形（基类指针）
    int shapeType;                          // 图形类型编号（1~5）
    double p1;                              // 图形参数（保存文件用）
    double p2;
    double p3;
    double userArea;                        // 用户答的面积
    double userPerimeter;                   // 用户答的周长
    double score;                           // 本题得分
    bool answered;                          // 是否做过
};

#endif
