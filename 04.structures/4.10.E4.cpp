#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
struct Product {
    string name;
    int price;
};
string product_info(Product product);
string product_info(Product product) {
    return product.name + ": " + to_string(product.price) + " yen";
}
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Product p0 = {"rice ball", 120};
    Product p1 = {"fried noodles", 390};
    cout << "MY SHOP MENU:\n";
    cout << product_info(p0) << "\n";
    cout << product_info(p1) << "\n";
    return 0;
}
