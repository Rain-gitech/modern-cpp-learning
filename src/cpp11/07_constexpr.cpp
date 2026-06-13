/*
理论摘要：
- constexpr 表示对象或函数具备参与常量表达式求值的能力，并非强制编译期执行。
- 同一个 constexpr 函数可因参数和上下文不同而在编译期或运行期求值。
- 常量表达式可用于 static_assert、数组边界和模板参数。
- 用户定义字面量适合表达领域单位，最好返回强类型而非无语义整数。
- 版本边界：C++11 对 constexpr 函数体的限制比 C++14/17 更严格。
详细理论：docs/theory/cpp11.md - 7. constexpr 与用户定义字面量
*/
#include <iostream>

using namespace std;

constexpr int square(int x) {
    return x * x;
}


constexpr int factorial(int n) {
    return n <= 1 ? 1 : n * factorial(n - 1);
}

constexpr int fibonacci(int n) {
    return n <= 1 ? n : fibonacci(n - 1) + fibonacci(n - 2);
}

constexpr double PI = 3.14159265358979323846;

class Point {
public:
    constexpr Point(double x, double y) : x(x), y(y) {}
    constexpr double getX() const { return x; }
    constexpr double getY() const { return y; }
private:
    double x, y;
};

constexpr double distance(const Point& p1, const Point& p2) {
    return (p1.getX() - p2.getX()) * (p1.getX() - p2.getX()) +
           (p1.getY() - p2.getY()) * (p1.getY() - p2.getY());
}

constexpr long long operator"" _km(unsigned long long km) {
    return km * 1000;
}

constexpr long double operator"" _deg(long double deg) {
    return deg * 3.14159265358979323846 / 180.0;
}

int main() {
    cout << "=== C++11: constexpr and User-defined Literals ===" << endl;

    cout << "\n--- constexpr Variables ---" << endl;
    constexpr int arrSize = square(5);
    int arr[arrSize];
    arr[0] = arrSize;
    cout << "Array size (square(5)): " << arrSize << endl;
    cout << "First array value: " << arr[0] << endl;
    cout << "PI: " << PI << endl;

    cout << "\n--- constexpr Functions ---" << endl;
    constexpr int fact5 = factorial(5);
    cout << "Factorial of 5: " << fact5 << endl;

    constexpr int fib10 = fibonacci(10);
    cout << "Fibonacci(10): " << fib10 << endl;

    int runtime = 5;
    int runtimeSquare = square(runtime);
    cout << "Square of runtime value " << runtime << ": " << runtimeSquare << endl;

    cout << "\n--- constexpr Classes ---" << endl;
    constexpr Point p1(0, 0);
    constexpr Point p2(3, 4);
    constexpr double distSq = distance(p1, p2);
    cout << "Distance squared between (0,0) and (3,4): " << distSq << endl;

    cout << "\n--- User-defined Literals ---" << endl;
    auto distance = 5_km;
    cout << "5 km in meters: " << distance << " m" << endl;

    auto angle = 90.0_deg;
    cout << "90 degrees in radians: " << angle << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：使用 C++11 合法的递归 constexpr 实现最大公约数，并验证 gcd(48, 18) == 6。
任务 B：定义 _MiB 用户字面量，使 4_MiB 表示四兆字节。
验收条件：最大公约数和容量字面量都能通过 static_assert。
参考答案：docs/solutions/cpp11.md - 7. constexpr 与字面量
*/
