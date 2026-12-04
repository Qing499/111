
#include "QuizBank.h"
#include "Question.h"
#include "Shape.h"

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

// 控制台中文显示（UTF-8）。注意 <windows.h> 要放在 using namespace std; 之前
#ifdef _WIN32
#include <windows.h>
#endif

void prepareConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
}

using namespace std;

// 取记录文件的完整路径：放在 exe 所在目录，这样不管从哪儿启动都能找到同一个文件
string getRecordPath()
{
    string path = "quiz_record.txt";
#ifdef _WIN32
    char exePath[MAX_PATH] = { 0 };
    if (GetModuleFileNameA(NULL, exePath, MAX_PATH) > 0)
    {
        string full(exePath);
        size_t pos = full.find_last_of('\\');      // 找到最后一个反斜杠
        if (pos != string::npos)
        {
            path = full.substr(0, pos + 1) + "quiz_record.txt";   // 取出目录，再拼文件名
        }
    }
#endif
    return path;
}

const string RECORD_FILE = getRecordPath();   // 保存记录的文件

int readInt(const string& prompt)
{
    int value = 0;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            return value;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "输入不合法，请输入整数。" << endl;
    }
}

//【实验二】问一下要不要重做：1 = 重做全部，2 = 只重做错题，0 = 不用
void askRedo(QuizBank& bank)
{
    if (bank.getCount() == 0)
    {
        return;
    }
    int what = readInt("要重做这些题吗？（1 = 重做全部，2 = 只重做错题，0 = 不用）：");
    if (what == 1)
    {
        bank.redoAll();
    }
    else if (what == 2)
    {
        bank.redoWrong();
    }
}

int main()
{
    prepareConsole();
    cout << fixed << setprecision(2);
    srand((unsigned int)time(NULL));

    cout << "==================================================" << endl;
    cout << "        简单几何图形题库系统（完整版）" << endl;
    cout << "==================================================" << endl;
    cout << "本程序会随机出正方形、长方形、圆形、三角形、梯形的题目，" << endl;
    cout << "你算出它的面积和周长就行啦！" << endl;

    //【实验一】定义对象：用带参构造函数创建一个题库对象
    QuizBank bank("几何图形练习题库");

    // 启动时问一下要不要读上次的记录
    cout << "记录文件：quiz_record.txt（就放在程序 exe 所在的那个文件夹里）" << endl;
    if (readInt("要读取上次保存的记录吗？（1 = 要，0 = 不要）：") == 1)
    {
        //【实验六】启动时读取上次保存的记录
        bank.loadFromFile(RECORD_FILE);
    }

    int choice = 0;
    do
    {
        cout << endl << "--------------------------------------------------" << endl;
        cout << "1. 开始一次练习（输入题目数）" << endl;
        cout << "2. 再增加一道题" << endl;
        cout << "3. 删除一道题" << endl;
        cout << "4. 查看全部题目（含答案）" << endl;
        cout << "5. 查看错题" << endl;
        cout << "6. 查看成绩汇总" << endl;
        cout << "7. 回看题目（上一题 / 下一题）" << endl;
        cout << "8. 保存记录到文件" << endl;
        cout << "9. 从文件读取记录" << endl;
        cout << "10. 清空题目和成绩" << endl;
        cout << "11. 重做错题" << endl;
        cout << "12. 重做全部题目" << endl;
        cout << "0. 退出程序（自动保存）" << endl;
        choice = readInt("请选择：");

        if (choice == 1)
        {
            int n = readInt("请输入这次要练习几道题：");
            //【实验三】随机出 n 道题（内部会 new 各种派生类对象）
            bank.makeQuestions(n);
            //【实验二】练习与判分；【实验四】判分时通过基类指针调用虚函数
            bank.startPractice();
        }
        else if (choice == 2)
        {
            //【实验五】vector 的 push_back
            bank.addOneQuestion();
        }
        else if (choice == 3)
        {
            int number = readInt("请输入要删除的是第几题：");
            if (bank.removeQuestion(number))
            {
                cout << "删除成功，现在共 " << bank.getCount() << " 道题。" << endl;
            }
            else
            {
                cout << "删除失败：没有这个题号。" << endl;
            }
        }
        else if (choice == 4)
        {
            bank.showAll();
            askRedo(bank);                  // 看完可以马上重做
        }
        else if (choice == 5)
        {
            bank.showWrong();
            if (bank.getWrongCount() > 0 &&
                readInt("要重做这些错题吗？（1 = 要，0 = 不要）：") == 1)
            {
                bank.redoWrong();           // 只重做错题
            }
        }
        else if (choice == 6)
        {
            bank.showSummary();
        }
        else if (choice == 7)
        {
            bank.review();
        }
        else if (choice == 8)
        {
            //【实验六】保存记录到文件
            bank.saveToFile(RECORD_FILE);
        }
        else if (choice == 9)
        {
            if (bank.loadFromFile(RECORD_FILE))
            {
                askRedo(bank);              // 读回来之后可以直接重做
            }
        }
        else if (choice == 10)
        {
            bank.clear();
            cout << "已清空。" << endl;
        }
        else if (choice == 11)
        {
            bank.redoWrong();
        }
        else if (choice == 12)
        {
            bank.redoAll();
        }
        else if (choice == 0)
        {
            cout << "退出前自动保存记录……" << endl;
            bank.saveToFile(RECORD_FILE);
            cout << "程序结束，再见！" << endl;
        }
        else
        {
            cout << "没有这个选项，请重新输入。" << endl;
        }
    } while (choice != 0);

    return 0;
}
