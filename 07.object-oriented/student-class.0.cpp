#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
// 科目のクラス
class Subject {
public:
    // メンバ変数
    string name; // 科目名
    int unit;    // 単位数
    // メンバ関数
    string info() {
        return "[" + name + " (" + to_string(unit) + ")]";
    }
};
// 学生のクラス
class Student {
public:
    string name;              // 氏名
    int id;                   // 学籍番号
    string department;        // 学科
    int grade;                // 学年
    vector<Subject> subjects; // 履修登録済み科目のベクター
    void add_subject(Subject s) { subjects.push_back(s); }
    string info() {
        string subject_label = "";
        for (int i = 0; i < subjects.size(); i++) {
            subject_label = subject_label + subjects[i].info() + " ";
        }
        return name + "(ID: " + to_string(id) + ") " + department +
             ", grade " + to_string(grade) + ", " + subject_label;
    }
};
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Subject cpp = {"C++", 3};
    Subject math = {"Math", 2};
    Student alice = {"Alice", 9999, "IT", 1, {}};
    Student bob = {"Bob", 9998, "DE", 2, {}};
    alice.add_subject(cpp);
    alice.add_subject(math);
    bob.add_subject(math);
    cout << alice.info() << "\n";
    cout << bob.info() << "\n";
    return 0;
};
