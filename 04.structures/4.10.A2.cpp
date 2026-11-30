#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;
struct Rational {
    int n;
    int d;
};

Rational new_rational(int n, int d);
bool eq(Rational x0, Rational x1);
Rational add(Rational x0, Rational x1);
Rational mul(Rational x0, Rational x1);
Rational inverse(Rational x);
string rational_info(Rational x);
Rational new_rational(int n, int d) {
    // ユークリッドの互除法で約分する。分母は正にそろえる。
    long long numerator = n;
    long long denominator = d;
    if (denominator < 0) {
        numerator = -numerator;
        denominator = -denominator;
    }
    long long a = numerator < 0 ? -numerator : numerator;
    long long b = denominator;
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return {static_cast<int>(numerator / a), static_cast<int>(denominator / a)};
}
bool eq(Rational x0, Rational x1) {
    return static_cast<long long>(x0.n) * x1.d ==
        static_cast<long long>(x1.n) * x0.d;
}
Rational add(Rational x0, Rational x1) {
    return new_rational(x0.n * x1.d + x1.n * x0.d, x0.d * x1.d);
}
Rational mul(Rational x0, Rational x1) {
    return new_rational(x0.n * x1.n, x0.d * x1.d);
}
Rational inverse(Rational x) {
    return new_rational(x.d, x.n);
}
string rational_info(Rational x) {
    Rational reduced = new_rational(x.n, x.d);
    return "(" + to_string(reduced.n) + "/" + to_string(reduced.d) + ")";
}
int main() {
    cout << unitbuf << boolalpha;   // 授業用の設定
    Rational x0 = {5, 2};
    Rational x1 = {-3, 4};
    Rational x2 = {10, 4};
    Rational x3 = {11, 6};
    cout << "eq(x0, x1): " << eq(x0, x1) << "\n";
    cout << "eq(x0, x2): " << eq(x0, x2) << "\n";
    cout << "add(x0, x1): " << rational_info(add(x0, x1)) << "\n";
    cout << "add(x1, x3): " << rational_info(add(x1, x3)) << "\n";
    cout << "mul(x0, x1): " << rational_info(mul(x0, x1)) << "\n";
    cout << "mul(x0, x3): " << rational_info(mul(x0, x3)) << "\n";
    cout << "inverse(x0): " << rational_info(inverse(x0)) << "\n";
    cout << "inverse(x1): " << rational_info(inverse(x1)) << "\n";
    return 0;
}
