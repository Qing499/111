
#include "Question.h"

#include <cmath>
#include <iostream>

using namespace std;

const double FULL_SCORE = 10.0;     // 每题满分
const double ANSWER_EPS = 0.01;     // 判分允许的误差（保留两位小数回答即可）

Question::Question(int numberValue, Shape* shapeValue, int type, double a1, double a2, double a3)
    : number(numberValue), shape(shapeValue), shapeType(type),
      p1(a1), p2(a2), p3(a3),
      userArea(0.0), userPerimeter(0.0), score(0.0), answered(false)
{
}

//【实验一】析构函数：释放题目里 new 出来的图形对象
Question::~Question()
{
    delete shape;                       // 图形对象是 new 出来的，这里释放
    shape = NULL;
}

void Question::setUserAnswer(double area, double perimeter)
{
    userArea = area;
    userPerimeter = perimeter;
    answered = true;
}

void Question::resetAnswer()
{
    userArea = 0.0;
    userPerimeter = 0.0;
    score = 0.0;
    answered = false;
}

// 通过基类指针调用虚函数：实际调用的是这个图形自己的 area()
//【实验四】多态的核心：shape 是 Shape*，调用的却是具体子类的 area()
double Question::correctArea() const
{
    return shape->area();
}

double Question::correctPerimeter() const
{
    return shape->perimeter();
}

//【实验二】判分：面积对 5 分、周长对 5 分，共 10 分
double Question::judge()
{
    score = 0.0;
    if (!answered)
    {
        return 0.0;
    }
    //【实验一】浮点数不能用 == 直接比较，用 fabs 差 < 0.01 判断"答对了"
    if (fabs(userArea - correctArea()) < ANSWER_EPS)
    {
        score += 5.0;                   // 面积答对得 5 分
    }
    if (fabs(userPerimeter - correctPerimeter()) < ANSWER_EPS)
    {
        score += 5.0;                   // 周长答对得 5 分
    }
    return score;
}

void Question::show() const
{
    cout << "第 " << number << " 题：";
    //【实验四】多态：同一个 show()，不同图形显示不同内容
    shape->show();                      // 多态：调用的到底是哪个子类的 show，看对象
    cout << "。请算它的面积和周长。" << endl;
}

void Question::showDetail() const
{
    show();
    cout << "        正确答案：面积 = " << correctArea()
         << "，周长 = " << correctPerimeter() << endl;

    if (answered)
    {
        cout << "        你的答案：面积 = " << userArea
             << "，周长 = " << userPerimeter
             << "，得分 = " << score << " 分" << endl;
    }
    else
    {
        cout << "        还没有做这道题。" << endl;
    }
}
