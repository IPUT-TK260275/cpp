#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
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
    // メンバ関数
    string info() { return to_string(year) + "/" + to_string(month) + "/" + to_string(mday); }
};
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Date d = { 2025, 11, 29 };
    //!! この初期化文はコンパイルエラーとなる．
    //!! コンストラクタをひとつ以上定義しているため構造体としての初期化は使えず，
    //!! またこの初期化子に対応するコンストラクタがないためである．
    return 0;
}
