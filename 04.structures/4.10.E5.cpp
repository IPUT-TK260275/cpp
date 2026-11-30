#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
struct Product {
    string name;
    int price;
};
struct OrderItem {
    Product product;
    int number;
};
string product_info(Product product);
int order_item_cost(OrderItem order_item);
string order_item_info(OrderItem order_item);
string product_info(Product product) {
    return product.name + ": " + to_string(product.price) + " yen";
}
int order_item_cost(OrderItem order_item) {
    return order_item.product.price * order_item.number;
}
string order_item_info(OrderItem order_item) {
    return product_info(order_item.product) + " * " + to_string(order_item.number) +
        " = " + to_string(order_item_cost(order_item)) + " yen";
}
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Product p0 = {"rice ball", 120};
    Product p1 = {"fried noodles", 390};
    OrderItem item0 = {p0, 3};
    OrderItem item1 = {p1, 2};
    cout << "MY SHOP MENU:\n";
    cout << product_info(p0) << "\n";
    cout << product_info(p1) << "\n";
    cout << "\n";
    cout << "YOUR ORDER:\n";
    cout << order_item_info(item0) << "\n";
    cout << order_item_info(item1) << "\n";
    cout << "\n";
    cout << "Cost for " + item0.product.name + ": ";
    cout << order_item_cost(item0) << " yen\n";
    cout << "Cost for " + item1.product.name + ": ";
    cout << order_item_cost(item1) << " yen\n";
    return 0;
}
