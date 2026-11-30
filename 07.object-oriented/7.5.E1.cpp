#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
class Takoyaki {
public:
    string content;
    int price;
    string info() { return "Takoyaki (" + content + "): " + to_string(price) + " yen"; }
};

int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Takoyaki t0 = {"tako", 350};
    Takoyaki t1 = {"cheese", 400};
    Takoyaki t2 = {"butakakuni", 450};
    cout << "MY TAKOYAKI SHOP MENU:\n";
    cout << t0.info() << "\n";
    cout << t1.info() << "\n";
    cout << t2.info() << "\n";
    return 0;
}
