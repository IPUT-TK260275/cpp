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
class Cart {
public:
    vector<CartItem> cart_items;
    Cart() {}
    Cart(vector<CartItem> cart_items0) { cart_items = cart_items0; }
    Cart(string csv_lines) {
        size_t start = 0;
        while (start < csv_lines.size()) {
            size_t end = csv_lines.find('\n', start);
            string line = csv_lines.substr(start, end == string::npos ? string::npos : end - start);
            if (!line.empty() && line.back() == '\r') { line.pop_back(); }
            if (!line.empty()) { add(CartItem(line)); }
            if (end == string::npos) { break; }
            start = end + 1;
        }
    }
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
    string csv_lines = "";
    // カート項目を表すカンマ区切り文字列がユーザから繰り返し入力されるので読み取る．
    // 空行が入力されたら読み取りを終了する．
    while (true) {
        string line;
        if (!getline(cin, line)) { break; }
        if (line == "") { break; }
        csv_lines += line + "\n";
    }
    cout << "YOUR INPUT:\n";
    cout << csv_lines << "\n";
    Cart cart = {csv_lines};
    cout << "YOUR CART (Total: " << cart.cost() << " yen):\n";
    cout << cart.info() << "\n";
    return 0;
}
