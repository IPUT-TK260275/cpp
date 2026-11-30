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
    int total_score() { return japanese + math + english; }
};

int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Score s = {"TK999999", 85, 92, 87};
    cout << s.id << "'s total score is " << s.total_score() << ".\n";
    return 0;
}
