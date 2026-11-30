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
struct Order {
    vector<OrderItem> order_items;
};
string product_info(Product product);
int order_item_cost(OrderItem order_item);
string order_item_info(OrderItem order_item);
int order_cost(Order order);
void print_order(Order order);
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
int order_cost(Order order) {
    int total = 0;
    for (OrderItem item : order.order_items) {
        total += order_item_cost(item);
    }
    return total;
}
void print_order(Order order) {
    for (OrderItem item : order.order_items) {
        cout << order_item_info(item) << "\n";
    }
    cout << "(Total: " << order_cost(order) << " yen)\n";
}
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Product p0 = {"rice ball", 120};
    Product p1 = {"fried noodles", 390};
    Product p2 = {"salad", 280};
    Product p3 = {"coffee", 150};
    OrderItem item0 = {p0, 3};
    OrderItem item1 = {p1, 2};
    OrderItem item2 = {p2, 1};
    OrderItem item3 = {p3, 1};
    Order order0 = { vector<OrderItem> {item0, item1, item2, item3} };
    OrderItem item4 = {p0, 2};
    OrderItem item5 = {p1, 4};
    OrderItem item6 = {p2, 5};
    OrderItem item7 = {p3, 8};
    Order order1 = { vector<OrderItem> {item4, item5, item6, item7} };
    cout << "MY SHOP MENU:\n";
    cout << product_info(p0) << "\n";
    cout << product_info(p1) << "\n";
    cout << product_info(p2) << "\n";
    cout << product_info(p3) << "\n";
    cout << "\n";
    cout << "YOUR ORDER 0:\n";
    print_order(order0);
    cout << "\n";
    cout << "YOUR ORDER 1:\n";
    print_order(order1);
    cout << "\n";
    cout << "Cost for Order 0: ";
    cout << order_cost(order0) << " yen\n";
    cout << "Cost for Order 1: ";
    cout << order_cost(order1) << " yen\n";
    return 0;
}
