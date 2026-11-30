#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
class Taiyaki {
public:
    string content;  // たい焼きの中身
    int price() {
        // 価格を返す関数
        if (content == "tsubuan") {
            return 120;
        }
        else if (content == "koshian") {
            return 140;
        }
        else {
            return 150;
        }
    }
};
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Taiyaki t0;
    t0.content = "tsubuan";
    cout << "t0: " << t0.content << ", " << t0.price() << " yen." << "\n";
    Taiyaki t1 = {"koshian"};
    cout << "t1: " << t1.content << ", " << t1.price() << " yen." << "\n";
    Taiyaki t2 = {"castard"};
    cout << "t2: " << t2.content << ", " << t2.price() << " yen." << "\n";
    return 0;
};
