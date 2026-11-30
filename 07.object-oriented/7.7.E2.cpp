#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
class Score {
public:
    string id;
    int japanese;
    int math;
    int english;
    Score(string csv_line) {
        size_t first = csv_line.find(',');
        size_t second = csv_line.find(',', first + 1);
        size_t third = csv_line.find(',', second + 1);
        id = csv_line.substr(0, first);
        japanese = stoi(csv_line.substr(first + 1, second - first - 1));
        math = stoi(csv_line.substr(second + 1, third - second - 1));
        english = stoi(csv_line.substr(third + 1));
    }
    int total_score() { return japanese + math + english; }
};

int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Score s0 = {"TK999999,85,92,87"};
    cout << s0.id << "'s total score is " << s0.total_score() << ".\n";
    Score s1 = {"TK999998,9,100,81"};
    cout << s1.id << "'s total score is " << s1.total_score() << ".\n";
    return 0;
}
