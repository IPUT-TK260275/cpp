#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
class Product {
public:
    string name;
    int price;
    string info() { return name + ": " + to_string(price) + " yen"; }
};

int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Product p0 = {"rice ball", 120};
    Product p1 = {"fried noodles", 390};
    cout << "MY SHOP MENU:\n";
    cout << p0.info() << "\n";
    cout << p1.info() << "\n";
    return 0;
}
