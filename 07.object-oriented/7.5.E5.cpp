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
class CartItem {
public:
    Product product;
    int number;
    int cost() { return product.price * number; }
    string info() {
        return product.name + ": " + to_string(product.price) + " * " +
            to_string(number) + " = " + to_string(cost()) + " yen";
    }
};

int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Product p0 = {"rice ball", 120};
    Product p1 = {"fried noodles", 390};
    CartItem item0 = {p0, 3};
    CartItem item1 = {p1, 2};
    cout << "MY SHOP MENU:\n";
    cout << p0.info() << "\n";
    cout << p1.info() << "\n";
    cout << "\n";
    cout << "YOUR CART:\n";
    cout << item0.info() << "\n";
    cout << item1.info() << "\n";
    cout << "Total: " << to_string(item0.cost() + item1.cost()) << " yen\n";
    return 0;
}
