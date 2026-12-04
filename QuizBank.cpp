
#include "QuizBank.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <fstream>

using namespace std;

// ----------------------------------------------------------------------------
// 构造函数与析构函数
// ----------------------------------------------------------------------------

QuizBank::QuizBank()
    : name("几何图形题库"), sessionScore(0.0), answeredCount(0)
{
}

QuizBank::QuizBank(const string& bankName)
    : name(bankName), sessionScore(0.0), answeredCount(0)
{
}

QuizBank::~QuizBank()
{
    clear();                            // 释放所有题目和图形对象
}

// ----------------------------------------------------------------------------
// 出题（new 子类对象，用基类指针存进题目）
// ----------------------------------------------------------------------------

//【实验三】按类型 new 出正方形/长方形/圆形/三角形/梯形对象（继承派生的应用）
Shape* QuizBank::createRandomShape(int& type, double& p1, double& p2, double& p3)
{
    p1 = 0.0;
    p2 = 0.0;
    p3 = 0.0;
    type = rand() % 5 + 1;              // 1 正方形 2 长方形 3 圆形 4 三角形 5 梯形

    if (type == 1)
    {
        p1 = rand() % 8 + 2;            // 边长 2 ~ 9
        //【实验三】new 一个派生类对象，返回时自动转成基类指针
        return new Square(p1);
    }
    if (type == 2)
    {
        p1 = rand() % 8 + 2;            // 宽
        p2 = rand() % 8 + 2;            // 高
        return new Rectangle(p1, p2);
    }
    if (type == 3)
    {
        p1 = rand() % 5 + 1;            // 半径 1 ~ 5
        return new Circle(p1);
    }
    if (type == 4)
    {
        int pick = rand() % 3;          // 用常见的勾股数，答案好算
        if (pick == 1) { p1 = 6; p2 = 8; p3 = 10; }
        else if (pick == 2) { p1 = 5; p2 = 5; p3 = 6; }
        else { p1 = 3; p2 = 4; p3 = 5; }
        return new Triangle(p1, p2, p3);
    }

    p1 = rand() % 5 + 2;                // 上底 2 ~ 6
    p2 = p1 + rand() % 4 + 1;           // 下底比上底大
    p3 = rand() % 5 + 2;                // 高
    return new Trapezoid(p1, p2, p3);
}

//【实验六】读文件时按"类型编号 + 参数"重新 new 出对应的图形对象
Shape* QuizBank::createShapeByType(int type, double p1, double p2, double p3)
{
    if (type == 1) { return new Square(p1); }
    if (type == 2) { return new Rectangle(p1, p2); }
    if (type == 3) { return new Circle(p1); }
    if (type == 4) { return new Triangle(p1, p2, p3); }
    if (type == 5) { return new Trapezoid(p1, p2, p3); }
    return NULL;
}

void QuizBank::makeQuestions(int n)
{
    clear();

    if (n <= 0)
    {
        cout << "题目数必须大于 0。" << endl;
        return;
    }
    if (n > 50)
    {
        cout << "一次最多 50 道题，已按 50 道出题。" << endl;
        n = 50;
    }

    for (int i = 0; i < n; ++i)
    {
        int type = 0;
        double p1 = 0.0;
        double p2 = 0.0;
        double p3 = 0.0;
        Shape* shape = createRandomShape(type, p1, p2, p3);
        //【实验五】push_back：把新题目加到 vector 末尾
        questions.push_back(new Question(i + 1, shape, type, p1, p2, p3));
    }
    cout << "已生成 " << questions.size() << " 道题。" << endl;
}

void QuizBank::addOneQuestion()
{
    int type = 0;
    double p1 = 0.0;
    double p2 = 0.0;
    double p3 = 0.0;
    Shape* shape = createRandomShape(type, p1, p2, p3);

    questions.push_back(new Question((int)questions.size() + 1, shape, type, p1, p2, p3));
    cout << "已增加一道题，现在共 " << questions.size() << " 道。" << endl;
}

bool QuizBank::removeQuestion(int number)
{
    for (int i = 0; i < (int)questions.size(); ++i)
    {
        if (questions[i]->getNumber() == number)
        {
            //【实验五】删除前先释放对象（题目析构时又会 delete 掉图形）
            delete questions[i];                    // 先释放题目（题目析构时会 delete 图形）
            //【实验五】erase：从 vector 里摘掉这个元素
            questions.erase(questions.begin() + i); // 再从 vector 里删除
            refreshAnswered();
            return true;
        }
    }
    return false;
}

// ----------------------------------------------------------------------------
// 练习与查看
// ----------------------------------------------------------------------------

void QuizBank::startPractice()
{
    if (isEmpty())
    {
        cout << "还没有题目，请先出题。" << endl;
        return;
    }

    sessionScore = 0.0;

    for (int i = 0; i < (int)questions.size(); ++i)
    {
        cout << endl << "----------------------------------------------" << endl;
        //【实验四】这里只写题目->show()，具体显示成正方形还是圆形由对象的实际类型决定
        questions[i]->show();

        double area = 0.0;
        double perimeter = 0.0;
        cout << "请输入面积（保留两位小数）：";
        cin >> area;
        cout << "请输入周长（保留两位小数）：";
        cin >> perimeter;

        questions[i]->setUserAnswer(area, perimeter);
        double score = questions[i]->judge();
        sessionScore += score;

        cout << "本题得 " << score << " 分。";
        if (score < 10.0)
        {
            cout << "正确答案：面积 = " << questions[i]->correctArea()
                 << "，周长 = " << questions[i]->correctPerimeter();
        }
        cout << endl;
    }

    refreshAnswered();
    cout << endl;
    showSummary();
}

void QuizBank::showAll() const
{
    if (isEmpty())
    {
        cout << "还没有题目。" << endl;
        return;
    }
    for (int i = 0; i < (int)questions.size(); ++i)
    {
        questions[i]->showDetail();
    }
}

void QuizBank::showWrong() const
{
    int wrong = 0;
    for (int i = 0; i < (int)questions.size(); ++i)
    {
        if (questions[i]->isAnswered() && questions[i]->getScore() < 10.0)
        {
            wrong++;
            questions[i]->showDetail();
        }
    }
    cout << "共 " << wrong << " 道做错（或没有全对）。" << endl;
}

void QuizBank::showSummary() const
{
    if (isEmpty())
    {
        cout << "还没有题目。" << endl;
        return;
    }
    cout << "========== 成绩汇总 ==========" << endl;
    cout << "题目数：" << questions.size() << "，已做：" << answeredCount << endl;
    cout << "卷面总分：" << questions.size() * 10.0 << " 分" << endl;
    cout << "累计得分：" << getTotalScore() << " 分" << endl;
    if (answeredCount > 0)
    {
        cout << "平均分：" << getTotalScore() / answeredCount << " 分" << endl;
    }
    cout << "本次练习得分：" << sessionScore << " 分" << endl;
    cout << "==============================" << endl;
}

// ----------------------------------------------------------------------------
// 重做题目
// ----------------------------------------------------------------------------

//【实验二】重做一道题：覆盖上一次的答案，重新判分
void QuizBank::redoOne(Question* q)
{
    cout << endl << "----------------------------------------------" << endl;
    q->show();

    double area = 0.0;
    double perimeter = 0.0;
    cout << "重新输入面积（保留两位小数）：";
    cin >> area;
    cout << "重新输入周长（保留两位小数）：";
    cin >> perimeter;

    q->setUserAnswer(area, perimeter);      // 覆盖上一次的答案
    double score = q->judge();              // 重新判分

    cout << "本次得 " << score << " 分。";
    if (score < 10.0)
    {
        cout << "正确答案：面积 = " << q->correctArea()
             << "，周长 = " << q->correctPerimeter();
    }
    cout << endl;
}

//【实验二】重做所有做错的题：只挑"做过而且没全对"的题
void QuizBank::redoWrong()
{
    int count = 0;
    for (int i = 0; i < (int)questions.size(); ++i)
    {
        Question* q = questions[i];
        if (q->isAnswered() && q->getScore() < 10.0)
        {
            redoOne(q);
            count++;
        }
    }

    if (count == 0)
    {
        cout << "没有可重做的错题。" << endl;
        return;
    }

    refreshAnswered();
    cout << "共重做 " << count << " 道错题。" << endl;
    showSummary();
}

//【实验六】配合读取记录：从文件读回上次的题目后，可以直接重做
void QuizBank::redoAll()
{
    if (isEmpty())
    {
        cout << "还没有题目，请先出题或读取记录。" << endl;
        return;
    }

    for (int i = 0; i < (int)questions.size(); ++i)
    {
        redoOne(questions[i]);
    }

    refreshAnswered();
    cout << "共重做 " << questions.size() << " 道题。" << endl;
    showSummary();
}

int QuizBank::getWrongCount() const
{
    int wrong = 0;
    for (int i = 0; i < (int)questions.size(); ++i)
    {
        if (questions[i]->isAnswered() && questions[i]->getScore() < 10.0)
        {
            wrong++;
        }
    }
    return wrong;
}

double QuizBank::getTotalScore() const
{
    double total = 0.0;
    for (int i = 0; i < (int)questions.size(); ++i)
    {
        total += questions[i]->getScore();
    }
    return total;
}

void QuizBank::review() const
{
    if (isEmpty())
    {
        cout << "还没有题目。" << endl;
        return;
    }

    int index = 0;
    while (true)
    {
        cout << endl;
        questions[index]->showDetail();
        cout << "1 上一题   2 下一题   0 返回：";

        int choice = 0;
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        if (choice == 0)
        {
            break;
        }
        if (choice == 1 && index > 0)
        {
            index--;
        }
        else if (choice == 2 && index < (int)questions.size() - 1)
        {
            index++;
        }
    }
}

void QuizBank::refreshAnswered()
{
    answeredCount = 0;
    for (int i = 0; i < (int)questions.size(); ++i)
    {
        if (questions[i]->isAnswered())
        {
            answeredCount++;
        }
    }
}

void QuizBank::clear()
{
    for (int i = 0; i < (int)questions.size(); ++i)
    {
        delete questions[i];            // 题目析构时会 delete 里面的图形
    }
    questions.clear();
    sessionScore = 0.0;
    answeredCount = 0;
}

// ----------------------------------------------------------------------------
// 文件保存与读取（每行一道题：类型 p1 p2 p3 用户面积 用户周长 得分 是否做过）
// ----------------------------------------------------------------------------

bool QuizBank::saveToFile(const string& fileName) const
{
    //【实验六】ofstream：打开文件准备写（保存题库和答题记录）
    ofstream out(fileName);
    if (!out)
    {
        cout << "保存失败：打不开记录文件。" << endl;
        return false;
    }

    out << questions.size() << endl;            // 第一行写题目数量
    for (int i = 0; i < (int)questions.size(); ++i)
    {
        Question* q = questions[i];
        out << q->getType() << " "
            << q->getP1() << " " << q->getP2() << " " << q->getP3() << " "
            << q->getUserArea() << " " << q->getUserPerimeter() << " "
            << q->getScore() << " " << (q->isAnswered() ? 1 : 0) << endl;
    }

    out.close();
    cout << "已保存 " << questions.size() << " 道题。" << endl;
    return true;
}

bool QuizBank::loadFromFile(const string& fileName)
{
    //【实验六】ifstream：打开文件准备读（恢复上次的题目）
    ifstream in(fileName);
    if (!in)
    {
        cout << "读取失败：还没有记录文件（第一次运行就是这样的，输入 0 跳过即可）。" << endl;
        return false;
    }

    clear();

    int total = 0;
    in >> total;
    if (total <= 0)
    {
        cout << "文件里没有题目。" << endl;
        in.close();
        return true;
    }

    for (int i = 0; i < total; ++i)
    {
        int type = 0;
        int flag = 0;
        double p1 = 0.0;
        double p2 = 0.0;
        double p3 = 0.0;
        double userArea = 0.0;
        double userPerimeter = 0.0;
        double score = 0.0;

        in >> type >> p1 >> p2 >> p3 >> userArea >> userPerimeter >> score >> flag;
        Shape* shape = createShapeByType(type, p1, p2, p3);
        if (shape == NULL)
        {
            continue;
        }

        Question* q = new Question(i + 1, shape, type, p1, p2, p3);
        if (flag == 1)
        {
            q->setUserAnswer(userArea, userPerimeter);
            q->judge();                     // 重新算一次得分，保证分数和答案一致
        }
        questions.push_back(q);
    }

    in.close();
    refreshAnswered();
    cout << "读取成功：共 " << questions.size()
         << " 道题，其中做过 " << answeredCount << " 道。" << endl;
    return true;
}
