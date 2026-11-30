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
    // メンバ関数
    string info() {
        return to_string(year) + "/" + to_string(month) + "/" + to_string(mday);
    }
};
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    string date_text;
    int year, month, mday;
    cout << "Alice's birthdate? (enter in format like 2000-12-31)\n";
    getline(cin, date_text);
    // メンバ変数に格納する値をそれぞれ作ってから単純な初期化文を実行する．
    year = stoi(date_text.substr(0, 4));  // date_textの0文字目から4文字分取り出してintに変換
    month = stoi(date_text.substr(5, 2)); // date_textの5文字目から2文字分取り出してintに変換
    mday = stoi(date_text.substr(8, 2));  // date_textの8文字目から2文字分取り出してintに変換
    Date birthdate_alice = {year, month, mday};
    cout << "Bob's birthdate? (enter in format like 2000-12-31)\n";
    getline(cin, date_text);
    // メンバ変数に格納する値をそれぞれ作ってから単純な初期化文を実行する．
    year = stoi(date_text.substr(0, 4));  // date_textの0文字目から4文字分取り出してintに変換
    month = stoi(date_text.substr(5, 2)); // date_textの5文字目から2文字分取り出してintに変換
    mday = stoi(date_text.substr(8, 2));  // date_textの8文字目から2文字分取り出してintに変換
    Date birthdate_bob = {year, month, mday};
    cout << "Alice was born on " + birthdate_alice.info() << ".\n";
    cout << "Bob was born on " + birthdate_bob.info() << ".\n";
    return 0;
}
