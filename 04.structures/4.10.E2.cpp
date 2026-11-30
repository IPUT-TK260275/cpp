#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
struct Score {
    string id;
    int japanese;
    int math;
    int english;
};
int total_score(Score score);
int total_score(Score score) {
    return score.japanese + score.math + score.english;
}
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Score s0 = {"TK999999", 85, 92, 87};
    Score s1 = {"TK999998", 84, 91, 86};
    cout << s0.id << "'s total score is " << total_score(s0) << ".\n";
    cout << s1.id << "'s total score is " << total_score(s1) << ".\n";
    return 0;
}
