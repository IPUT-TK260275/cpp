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
class Cart {
public:
    vector<CartItem> cart_items;
    void add(CartItem item) { cart_items.push_back(item); }
    int cost() {
        int total = 0;
        for (CartItem item : cart_items) { total += item.cost(); }
        return total;
    }
    string info() {
        string result;
        for (CartItem item : cart_items) { result += item.info() + "\n"; }
        return result + "(Total: " + to_string(cost()) + " yen)";
    }
};

int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Product p0 = {"rice ball", 120};
    Product p1 = {"fried noodles", 390};
    Product p2 = {"salad", 280};
    Product p3 = {"coffee", 150};
    CartItem item0 = {p0, 3};
    CartItem item1 = {p1, 2};
    CartItem item2 = {p2, 1};
    CartItem item3 = {p3, 1};
    Cart cart = { {} };
    cart.add(item0);
    cart.add(item1);
    cart.add(item2);
    cart.add(item3);
    cout << "MY SHOP MENU:\n";
    cout << p0.info() << "\n";
    cout << p1.info() << "\n";
    cout << p2.info() << "\n";
    cout << p3.info() << "\n";
    cout << "\n";
    cout << "YOUR CART (Total: " << cart.cost() << " yen):\n";
    cout << cart.info() << "\n";
    return 0;
}
