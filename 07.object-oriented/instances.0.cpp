#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
// クラスの定義文とインスタンスの生成・初期化・メンバ変数の更新と参照の例
// ものごとの回数を数えるための Counter クラス
class Counter {
public:
    // メンバ変数
    int value;
    // メンバ関数
    int get_value() { return value; }
    void set_value(int v) { value = v; }
    int count() {
        value = value + 1;
        return value;
    }
};
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Counter counter0;   // Counter インスタンスの生成
    counter0.value = 0; // メンバ変数の値の更新
    cout << "counter0.value: " << counter0.value  << "\n";
    Counter counter1 = { 1 };  // Counter インスタンスの初期化
    cout << "counter1.value: " << counter1.value  << "\n";
    return 0;
};
