#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
struct Taiyaki {
    string content;
    int price;
};
// 関数宣言
void print_label(Taiyaki t);
// 関数定義
void print_label(Taiyaki t) {
    cout << "Taiyaki (" << t.content << "): " << t.price << " yen\n";
}
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Taiyaki t0 = {"tsubuan", 120};
    Taiyaki t1 = {"koshian", 140};
    Taiyaki t2 = {"custard", 180};
    cout << "MY TAIYAKI SHOP MENU:\n";
    print_label(t0);
    print_label(t1);
    print_label(t2);
    return 0;
}
