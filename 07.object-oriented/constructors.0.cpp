#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
// ユーザから入力される2025-04-01のような日付形式の文字列からDateインスタンスを生成する例
// 日付のクラス
class Date {
public:
    // メンバ変数
    int year;    // 年
    int month;   // 月
    int mday;    // 日
    // コンストラクタ
    Date(string date_text) {
        // date_text ("2000-12-31" の形式の文字列) を用いて初期化する
        year = stoi(date_text.substr(0, 4));  // date_textの0文字目から4文字分取り出してintに変換
        month = stoi(date_text.substr(5, 2)); // date_textの5文字目から2文字分取り出してintに変換
        mday = stoi(date_text.substr(8, 2));  // date_textの8文字目から2文字分取り出してintに変換
    }
    Date(int n) {
        // 2001年1月1日を1日目としてn日目の日付で初期化する
        // (ただしこのコンストラクタは 1 <= n && n <= 31 の場合のみに対応するもの)
        year = 2001;
        month = 1;
        mday = n;
    }
    // メンバ関数
    string info() {
        return to_string(year) + "/" + to_string(month) + "/" + to_string(mday);
    }
};
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    int year, month, mday;
    cout << "Alice's birthdate? (enter in format like 2000-12-31)\n";
    string date_text;
    getline(cin, date_text);
    Date birthdate_alice = {date_text}; // コンストラクタ Date(string date_text) で初期化
    cout << "Bob's birthdate? (enter a positive integer n <= 31)\n";
    string n_text;
    getline(cin, n_text);
    int n = stoi(n_text);
    Date birthdate_bob = {n};   // コンストラクタ Date(int n) で初期化
    cout << "Alice was born on " + birthdate_alice.info() << ".\n";
    cout << "Bob was born on " + birthdate_bob.info() << ".\n";
    return 0;
}
