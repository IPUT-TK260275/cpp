#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
// メンバ関数の呼び出しの例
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
    Counter counter0 = { 0 };   // Counter インスタンスの初期化
    // インスタンス counter0 の value を get_value メンバ関数を用いて取得して印字する
    cout << "counter0.value: " << counter0.get_value() << "\n"; // 0 が印字される
    counter0.count();   // インスタンス counter0 のメンバ変数 value が1増える
    cout << "counter0.value: " << counter0.get_value() << "\n"; // 1 が印字される
    cout << "\n";
    Counter counter1 = { 0 };   // Counter インスタンスの初期化
    // インスタンス counter1 の value を get_value メンバ関数を用いて取得して印字する
    cout << "counter1.value: " << counter1.get_value() << "\n"; // 0 が印字される
    counter1.set_value(1); // インスタンス counter1 のメンバ変数 value の値を 1 に更新する
    cout << "counter1.value: " << counter1.get_value() << "\n"; // 1 が印字される
    cout << "\n";
    cout << "Count Up:\n";
    cout << "counter0.value: " << counter0.count() << "\n";     // 2 が印字される
    cout << "counter0.value: " << counter0.count() << "\n";     // 3 が印字される
    cout << "counter0.value: " << counter0.count() << "\n";     // 4 が印字される
    cout << "\n";
    // インスタンス counter1 のデータに変化はない
    cout << "counter1.value: " << counter1.get_value() << "\n"; // 1 が印字される
    return 0;
};
