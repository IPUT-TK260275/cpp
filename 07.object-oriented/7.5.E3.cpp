#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
class Vector {
public:
    double x;
    double y;
    Vector add(Vector v) { return {x + v.x, y + v.y}; }
    Vector scale(double c) { return {c * x, c * y}; }
    string info() { return "(" + to_string(x) + ", " + to_string(y) + ")"; }
};

int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Vector v0 = {2, 3};
    Vector v1 = {4, 5};
    double c = 6;
    cout << "v0: " << v0.info() << "\n";
    cout << "v1: " << v1.info() << "\n";
    cout << "c: " << c << "\n";
    cout << "v0 + v1: " << v0.add(v1).info() << "\n";
    cout << "c * v0: " << v0.scale(c).info() << "\n";
    return 0;
}
