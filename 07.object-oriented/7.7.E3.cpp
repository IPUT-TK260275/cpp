#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
class Product {
public:
    string name;
    int price;
    Product() {}
    Product(string name0, int price0) { name = name0; price = price0; }
    string info() { return name + ": " + to_string(price) + " yen"; }
};
class CartItem {
public:
    Product product;
    int number;
    CartItem() {}
    CartItem(Product product0, int number0) { product = product0; number = number0; }
    CartItem(string name0, int price0, int number0) {
        product = Product(name0, price0);
        number = number0;
    }
    CartItem(string csv_line) {
        size_t first = csv_line.find(',');
        size_t second = csv_line.find(',', first + 1);
        product = Product(csv_line.substr(0, first),
            stoi(csv_line.substr(first + 1, second - first - 1)));
        number = stoi(csv_line.substr(second + 1));
    }
    int cost() { return product.price * number; }
    string info() {
        return product.name + ": " + to_string(product.price) + " * " +
            to_string(number) + " = " + to_string(cost()) + " yen";
    }
};

int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Product p0;
    p0.name = "sandwitch";
    p0.price = 320;
    CartItem item0;
    item0.product = p0;
    item0.number = 2;
    Product p1 = {"fried chicken", 250};
    CartItem item1 = {p1, 1};
    CartItem item2 = {"salad", 180, 1};;
    CartItem item3 = {"macaron,110,3"};;
    cout << "YOUR CART:\n";
    cout << item0.info() << "\n";
    cout << item1.info() << "\n";
    cout << item2.info() << "\n";
    cout << item3.info() << "\n";
    int total = 0;
    total = total + item0.cost();
    total = total + item1.cost();
    total = total + item2.cost();
    total = total + item3.cost();
    cout << "Total: " << to_string(total) << " yen\n";
    return 0;
}
