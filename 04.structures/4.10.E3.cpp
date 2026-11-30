#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
struct Vector {
    double x;
    double y;
};
Vector add(Vector v, Vector w);
Vector mul(double c, Vector v);
string vector_info(Vector v);
Vector add(Vector v, Vector w) {
    return {v.x + w.x, v.y + w.y};
}
Vector mul(double c, Vector v) {
    return {c * v.x, c * v.y};
}
string vector_info(Vector v) {
    return "(" + to_string(v.x) + ", " + to_string(v.y) + ")";
}
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Vector v0 = {2, 3};
    Vector v1 = {4, 5};
    Vector v2 = {6.5, 7.5};
    Vector v3 = {8.5, 9.5};
    double c0 = 10;
    double c1 = 11.5;
    cout << "v0: " << vector_info(v0) << "\n";
    cout << "v1: " << vector_info(v1) << "\n";
    cout << "v2: " << vector_info(v2) << "\n";
    cout << "v3: " << vector_info(v3) << "\n";
    cout << "c0: " << c0 << "\n";
    cout << "c1: " << c1 << "\n";
    cout << "v0 + v1: " << vector_info(add(v0, v1)) << "\n";
    cout << "v2 + v3: " << vector_info(add(v2, v3)) << "\n";
    cout << "c0 * v0: " << vector_info(mul(c0, v0)) << "\n";
    cout << "c1 * v2: " << vector_info(mul(c1, v2)) << "\n";
    return 0;
}
