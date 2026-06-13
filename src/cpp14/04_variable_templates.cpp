/*
理论摘要：
- 变量模板直接表示“按模板参数生成变量”，减少类模板静态成员的样板。
- 它适合数学常量、类型特征值和按类型变化的配置。
- 变量模板支持显式特化与偏特化。
- C++14 中头文件定义仍需理解链接与 ODR；C++17 inline 变量进一步简化共享实体。
- 工程建议：变量模板应保持不可变，避免制造隐蔽的全局可变状态。
详细理论：docs/theory/cpp14.md - 14. 变量模板
*/
#include <iostream>
#include <string>
#include <vector>

using namespace std;

template<typename T>
constexpr T pi = T(3.14159265358979323846);

template<typename T>
T defaultValue = T{};

template<typename T>
constexpr T e = T(2.718281828459045);

template<typename T>
struct MathConstants {
    static const T pi;
    static const T e;
};

template<typename T>
const T MathConstants<T>::pi = T(3.14159265358979323846);

template<typename T>
const T MathConstants<T>::e = T(2.718281828459045);

template<typename T, int N>
constexpr T arrayValue = T(N);

template<typename T>
class Container {
public:
    static T default_value;
};

template<typename T>
T Container<T>::default_value = T{};

template<typename T>
std::vector<T> emptyVector = std::vector<T>{};

int main() {
    cout << "=== C++14: Variable Templates ===" << endl;

    cout << "\n--- Basic Variable Template ---" << endl;
    cout << "pi<float> = " << pi<float> << endl;
    cout << "pi<double> = " << pi<double> << endl;
    cout << "pi<long double> = " << pi<long double> << endl;

    cout << "\n--- Default Value Template ---" << endl;
    cout << "defaultValue<int> = " << defaultValue<int> << endl;
    cout << "defaultValue<double> = " << defaultValue<double> << endl;
    cout << "defaultValue<string> = \"" << defaultValue<string> << "\"" << endl;

    cout << "\n--- e Constant ---" << endl;
    cout << "e<float> = " << e<float> << endl;
    cout << "e<double> = " << e<double> << endl;

    cout << "\n--- Comparison with Class Static Members ---" << endl;
    cout << "MathConstants<double>::pi = " << MathConstants<double>::pi << endl;
    cout << "pi<double> = " << pi<double> << endl;
    cout << "MathConstants<double>::e = " << MathConstants<double>::e << endl;
    cout << "e<double> = " << e<double> << endl;

    cout << "\n--- Multiple Template Parameters ---" << endl;
    cout << "arrayValue<int, 5> = " << arrayValue<int, 5> << endl;
    cout << "arrayValue<double, 10> = " << arrayValue<double, 10> << endl;

    cout << "\n--- Class Static Variable vs Variable Template ---" << endl;
    cout << "Container<int>::default_value = " << Container<int>::default_value << endl;
    cout << "defaultValue<int> = " << defaultValue<int> << endl;

    cout << "\n--- Variable Template with Container ---" << endl;
    auto& vecInt = emptyVector<int>;
    auto& vecString = emptyVector<string>;
    cout << "emptyVector<int> size: " << vecInt.size() << endl;
    cout << "emptyVector<string> size: " << vecString.size() << endl;

    cout << "\n--- Using in Calculations ---" << endl;
    double radius = 5.0;
    double area = pi<double> * radius * radius;
    cout << "Area of circle with radius " << radius << ": " << area << endl;

    float radiusf = 3.0f;
    float areaf = pi<float> * radiusf * radiusf;
    cout << "Area (float) with radius " << radiusf << ": " << areaf << endl;

    cout << "\n--- constexpr Usage ---" << endl;
    constexpr double doublePi = pi<double>;
    constexpr float floatPi = pi<float>;
    cout << "constexpr doublePi: " << doublePi << endl;
    cout << "constexpr floatPi: " << floatPi << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：定义适用于 float、double、long double 的 golden_ratio<T>。
任务 B：定义普通类型为 false、指针类型为 true 的 is_pointer_value<T>。
验收条件：结果可用于 static_assert，不使用运行时类型判断。
参考答案：docs/solutions/cpp14.md - 14. 变量模板
*/
