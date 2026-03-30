#include <iostream>
#include<string>
#include<vector>
#include<fstream>
using namespace std;

struct Student {
    string name;
    int score;
};

int main()
{
    vector<Student>students;
    //尝试打开文件
    ifstream inFile("D:\occupation\StudentManagementSystem\student.txt");
    //如果文件成功打开
        if (inFile) {
            Student stu;
            while (inFile >> stu.name>> stu.score) {
                students.push_back(stu);
            }
            inFile.close();
            cout << "已加载" << students.size() << "条学生记录" << endl;
        }
    int choice;
    bool running = true;

    while (running) {
        //显示菜单
        cout << "      学生信息管理系统     " << endl;
        cout << "1.添加学生" << endl;
        cout << "2.显示所有学生" << endl;
        cout << "3.退出" << endl;
        cout << "4.计算平均分" << endl;
        cout << "5.删除学生" << endl;
        cout << "6.查找学生" << endl;
        cout << "请选择" << endl;
        cin >> choice;
        //添加学生
        if (choice == 1) {
            Student stu;
            cout << "请输入学生的姓名" << endl;
            cin >> stu.name;
            cout << "请输入学生的分数" << endl;
            cin >> stu.score;
            students.push_back(stu);
            cout << "添加成功！" << endl;
            ofstream outFile("D:\occupation\StudentManagementSystem\student.txt");
            //截断模式，可以使用ios：app
            for (int i = 0; i < students.size(); i++)
            {
                outFile << students[i].name << " " << students[i].score << endl;
                
            }
            outFile.close();
        }
        //显示所有学生
        else if (choice == 2) {
            if (students.empty()) {
                cout << "暂无学生信息" << endl;
            }
            else {
                for (int i = 0; i < students.size(); i++) {
                    cout << "姓名：" << students[i].name << "\n" << "分数：" << students[i].score << endl;
                }
            }  
        }
        //退出
        else if (choice == 3) {
            cout << "谢谢使用，再见！" << endl;
            running = false;
        }
        //计算平均分
        else if (choice == 4) {
            int total = 0;
            for (int i = 0; i < students.size(); i++)
            {
                total += students[i].score;
            }
            double average = (double)total / students.size();
            cout << "班级平均分为" << average << endl;
        }
        //删除学生
        else if (choice == 5) {
            if (students.empty()) {
                cout << "暂无学生，无法删除" << endl;
            }
            else {
                string delname;
                cout << "请输入要删除学生的姓名" << endl;
                cin >> delname;
                bool found = false;

                for (auto i = students.begin(); i != students.end(); i++)
                {
                    if (i->name == delname) {
                        students.erase(i);
                        cout << "删除成功" << endl;
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    cout << "未找到该学生" << endl;
                }
                //删除后同步到文件（覆盖写入）
                ofstream outFile("D:\occupation\StudentManagementSystem\student.txt");
                for (int i = 0; i < students.size(); i++)
                {
                    outFile << students[i].name << " " << students[i].score << endl;

                }
                outFile.close();
            }
            
        }
        //查找学生成绩
        else if (choice == 6) {
            string findName;
            cout << "请输入需要查找的学生姓名" << endl;
            cin >> findName;
            bool onFound = false;
            for (auto it = students.begin(); it != students.end(); it++) {
                if (it->name == findName) {
                    cout << it->score << endl;;
                    onFound = true;
                        break;
                }

            }
            if (!onFound) {
                cout << "未找到该学生" << endl;
            }
        }
        else {
            cout << "无效选择，请重新输入" << endl;
        } 
    }
}
