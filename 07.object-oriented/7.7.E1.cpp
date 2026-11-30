#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
class Takoyaki {
public:
    string content;
    int price;
    Takoyaki() {}
    Takoyaki(string content0) { content = content0; price = 350; }
    Takoyaki(string content0, int price0) { content = content0; price = price0; }
    string info() { return "Takoyaki (" + content + "): " + to_string(price) + " yen"; }
};

int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Takoyaki t0 = {"tako"};
    Takoyaki t1;
    Takoyaki t2 = {"butakakuni", 450};
    t1.content = "cheese";
    t1.price = 400;
    cout << "MY TAKOYAKI SHOP MENU:\n";
    cout << t0.info() << "\n";
    cout << t1.info() << "\n";
    cout << t2.info() << "\n";
    return 0;
}
