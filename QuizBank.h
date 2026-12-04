
#ifndef QUIZBANK_H
#define QUIZBANK_H

#include "Question.h"

#include <string>
#include <vector>

//【实验二】题库类：把很多道题目组织起来（整体—部分）；【实验五】用 vector 管理
class QuizBank
{
public:
    QuizBank();
    QuizBank(const std::string& bankName);
    ~QuizBank();

    void setName(const std::string& bankName) { name = bankName; }
    std::string getName() const { return name; }

    int getCount() const { return (int)questions.size(); }
    bool isEmpty() const { return questions.empty(); }
    int getWrongCount() const;              // 做错的题有几道

    // 出题与增删（vector 的 push_back / erase）
    void makeQuestions(int n);              // 随机出 n 道题
    void addOneQuestion();                  // 再加一道题
    bool removeQuestion(int number);        // 删除第几道题

    // 练习与查看
    void startPractice();                   // 开始练习
    void showAll() const;                   // 全部题目
    void showWrong() const;                 // 错题
    void showSummary() const;               // 成绩汇总
    void review() const;                    // 回看：上一题 / 下一题
    void redoWrong();                       // 重做做错的题
    void redoAll();                         // 重做全部题目
    double getTotalScore() const;           // 所有题目的累计得分
    void clear();                           // 清空

    // 文件保存与读取（fstream）
    //【实验六】文件输入输出流：把题库和答题记录存到文件 / 从文件读回来
    bool saveToFile(const std::string& fileName) const;
    bool loadFromFile(const std::string& fileName);

private:
    std::string name;
    //【实验五】vector 容器：可以随时增加、删除题目
    std::vector<Question*> questions;       // 题目指针的 vector

    double sessionScore;                    // 本次练习总分
    int answeredCount;                      // 已做题数

    // 随机创建一个图形对象，返回基类指针，并用引用参数带回类型和参数
    //【实验三】随机 new 一个派生类对象；【实验四】返回基类指针 Shape*
    Shape* createRandomShape(int& type, double& p1, double& p2, double& p3);
    // 根据类型和参数重新创建图形对象（读文件时用）
    Shape* createShapeByType(int type, double p1, double p2, double p3);

    void refreshAnswered();                 // 重新统计已做题数
    void redoOne(Question* q);              // 重做单道题：重新作答、重新判分
};

#endif
