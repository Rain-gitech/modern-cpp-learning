/*
理论摘要：
- 折叠表达式用一个运算符归约参数包，替代递归模板展开。
- 四种形式由一元/二元和左/右折叠组合而成。
- 支持空参数包时应选择语义正确的单位元，例如加法 0、逻辑与 true。
- 折叠只简化展开语法，不保证运算满足结合律或避免溢出。
- 常见陷阱：减法、除法和流操作中，左折叠与右折叠结果可能不同。
详细理论：docs/theory/cpp17.md - 20. 折叠表达式
*/
#include <iostream>
#include <string>
#include <vector>

using namespace std;

template<typename... Args>
auto sum(Args... args) {
    return (... + args);
}


template<typename... Args>
auto product(Args... args) {
    return (args * ...);
}

template<typename... Args>
auto sumWithZero(Args... args) {
    return (0 + ... + args);
}

template<typename... Args>
auto productWithOne(Args... args) {
    return (args * ... * 1);
}

template<typename... Args>
bool allTrue(Args... args) {
    return (... && args);
}

template<typename... Args>
bool anyTrue(Args... args) {
    return (... || args);
}

template<typename... Args>
void print(Args... args) {
    (cout << ... << args) << endl;
}

template<typename... Args>
void printWithSpaces(Args... args) {
    ((cout << args << " "), ...) << endl;
}

template<typename T, typename... Args>
void pushBackAll(vector<T>& vec, Args... args) {
    (vec.push_back(args), ...);
}

template<typename... Args>
auto average(Args... args) {
    return (... + args) / sizeof...(args);
}

template<typename... Args>
auto concatenate(Args... args) {
    return (args + ...);
}

template<typename... Args>
string concatenateWithSpace(Args... args) {
    string result;
    ((result += args + " "), ...);
    if (!result.empty()) {
        result.pop_back();
    }
    return result;
}

template<typename... Args>
bool allGreaterThan(int threshold, Args... args) {
    return (... && (args > threshold));
}

int main() {
    cout << "=== C++17: Fold Expressions ===" << endl;

    cout << "\n--- Unary Right Fold (Sum) ---" << endl;
    cout << "sum(1, 2, 3, 4, 5) = " << sum(1, 2, 3, 4, 5) << endl;
    cout << "sum(10, 20, 30) = " << sum(10, 20, 30) << endl;
    cout << "sum(1.5, 2.5, 3.5) = " << sum(1.5, 2.5, 3.5) << endl;

    cout << "\n--- Unary Right Fold (Product) ---" << endl;
    cout << "product(2, 3, 4) = " << product(2, 3, 4) << endl;
    cout << "product(1, 2, 3, 4, 5) = " << product(1, 2, 3, 4, 5) << endl;

    cout << "\n--- Binary Left Fold ---" << endl;
    cout << "sumWithZero() = " << sumWithZero() << endl;
    cout << "sumWithZero(1, 2, 3) = " << sumWithZero(1, 2, 3) << endl;
    cout << "productWithOne() = " << productWithOne() << endl;
    cout << "productWithOne(2, 3, 4) = " << productWithOne(2, 3, 4) << endl;

    cout << "\n--- Logical AND Fold ---" << endl;
    cout << "allTrue(true, true, true) = " << boolalpha << allTrue(true, true, true) << endl;
    cout << "allTrue(true, false, true) = " << allTrue(true, false, true) << endl;
    cout << "allTrue() = " << allTrue() << endl;

    cout << "\n--- Logical OR Fold ---" << endl;
    cout << "anyTrue(false, false, false) = " << anyTrue(false, false, false) << endl;
    cout << "anyTrue(false, true, false) = " << anyTrue(false, true, false) << endl;
    cout << "anyTrue() = " << anyTrue() << endl;

    cout << "\n--- Comma Operator Fold ---" << endl;
    cout << "print(): "; print();
    cout << "print(1, 2, 3): "; print(1, 2, 3);
    cout << "print(\"Hello\", \" \", \"World\"): "; print("Hello", " ", "World");

    cout << "\n--- Comma Fold with Spaces ---" << endl;
    cout << "printWithSpaces(1, 2, 3): "; printWithSpaces(1, 2, 3);
    cout << "printWithSpaces(\"a\", \"b\", \"c\"): "; printWithSpaces("a", "b", "c");

    cout << "\n--- Fold with Container ---" << endl;
    vector<int> vec;
    pushBackAll(vec, 10, 20, 30, 40, 50);
    cout << "Vector after pushBackAll: ";
    for (int n : vec) cout << n << " ";
    cout << endl;

    cout << "\n--- Average ---" << endl;
    cout << "average(1, 2, 3, 4, 5) = " << average(1, 2, 3, 4, 5) << endl;
    cout << "average(10.0, 20.0, 30.0) = " << average(10.0, 20.0, 30.0) << endl;

    cout << "\n--- String Concatenation ---" << endl;
    cout << "concatenate(\"a\", \"b\", \"c\") = \"" << concatenate(string("a"), string("b"), string("c")) << "\"" << endl;
    cout << "concatenateWithSpace(\"Hello\", \"from\", \"C++17\") = \"" << concatenateWithSpace(string("Hello"), string("from"), string("C++17")) << "\"" << endl;

    cout << "\n--- Custom Condition ---" << endl;
    cout << "allGreaterThan(5, 10, 15, 20) = " << allGreaterThan(5, 10, 15, 20) << endl;
    cout << "allGreaterThan(10, 5, 15, 20) = " << allGreaterThan(10, 5, 15, 20) << endl;

    cout << "\n--- Comparison with C++11/14 ---" << endl;
    cout << "Before C++17: Need recursive template functions or initializer_list tricks" << endl;
    cout << "With C++17: Simple and concise fold expressions" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：实现支持空参数包的 sum(Args...)，空参数返回 0。
任务 B：实现 all(Args...) 和按顺序调用函数的 callAll(Functions...)。
验收条件：sum() == 0、sum(1,2,3) == 6、all() == true，函数调用顺序稳定。
参考答案：docs/solutions/cpp17.md - 20. 折叠表达式
*/
