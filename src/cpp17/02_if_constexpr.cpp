/*
理论摘要：
- if constexpr 根据编译期条件选择模板分支，未选择分支不会针对当前实参实例化。
- 它能把部分 SFINAE 重载合并为一个更直接的函数模板。
- 条件必须可在编译期转换为 bool。
- 它不完全替代 SFINAE、tag dispatch 或 concepts，特别是接口重载约束。
- 常见陷阱：丢弃分支仍需语法合法，不依赖模板参数的错误可能立即诊断。
详细理论：docs/theory/cpp17.md - 19. if constexpr
*/
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

using namespace std;

template<typename T>
void printTypeInfo(T value) {
    if constexpr (is_integral_v<T>) {
        cout << "Integral type: " << value << endl;
    } else if constexpr (is_floating_point_v<T>) {
        cout << "Floating point type: " << value << endl;
    } else if constexpr (is_same_v<T, string>) {
        cout << "String type: \"" << value << "\"" << endl;
    } else {
        cout << "Other type" << endl;
    }
}


template<typename T>
auto getValue(T t) {
    if constexpr (is_pointer_v<T>) {
        return *t;
    } else {
        return t;
    }
}

template<typename T, size_t N>
void processArray(const T (&arr)[N]) {
    if constexpr (N == 0) {
        cout << "Empty array" << endl;
    } else if constexpr (N == 1) {
        cout << "Single element: " << arr[0] << endl;
    } else {
        cout << "Array with " << N << " elements. First: " << arr[0] << ", Last: " << arr[N-1] << endl;
    }
}

template<typename T>
class Container {
public:
    void add(const T& item) {
        if constexpr (is_arithmetic_v<T>) {
            cout << "Adding arithmetic value: " << item << endl;
            data.push_back(item);
        } else if constexpr (is_same_v<T, string>) {
            cout << "Adding string: \"" << item << "\"" << endl;
            data.push_back(item);
        } else {
            cout << "Adding other type" << endl;
            data.push_back(item);
        }
    }

    size_t size() const { return data.size(); }

private:
    vector<T> data;
};

template<typename T>
std::enable_if_t<std::is_integral_v<T>, T> process(T value) {
    cout << "Processing integral: " << value << endl;
    return value * 2;
}

template<typename T>
std::enable_if_t<std::is_floating_point_v<T>, T> process(T value) {
    cout << "Processing floating point: " << value << endl;
    return value * 2.0;
}

template<typename T>
auto processWithConstexpr(T value) {
    if constexpr (is_integral_v<T>) {
        cout << "Constexpr integral: " << value << endl;
        return value * 2;
    } else if constexpr (is_floating_point_v<T>) {
        cout << "Constexpr floating point: " << value << endl;
        return value * 2.0;
    }
}

int main() {
    cout << "=== C++17: if constexpr ===" << endl;

    cout << "\n--- Basic Type Dispatch ---" << endl;
    printTypeInfo(42);
    printTypeInfo(3.14);
    printTypeInfo(string("Hello"));
    printTypeInfo(1.0f);

    cout << "\n--- Pointer vs Value ---" << endl;
    int x = 100;
    int* px = &x;
    cout << "getValue(px): " << getValue(px) << endl;
    cout << "getValue(x): " << getValue(x) << endl;

    cout << "\n--- Compile-time Array Processing ---" << endl;
    int arr1[] = {42};
    int arr5[] = {1, 2, 3, 4, 5};
    processArray(arr1);
    processArray(arr5);

    cout << "\n--- Class with if constexpr ---" << endl;
    Container<int> intContainer;
    intContainer.add(10);
    intContainer.add(20);
    cout << "intContainer size: " << intContainer.size() << endl;

    Container<string> strContainer;
    strContainer.add("apple");
    strContainer.add("banana");
    cout << "strContainer size: " << strContainer.size() << endl;

    cout << "\n--- Comparison with SFINAE ---" << endl;
    cout << "With SFINAE (two functions):" << endl;
    process(10);
    process(3.14);

    cout << "\nWith if constexpr (one function):" << endl;
    processWithConstexpr(20);
    processWithConstexpr(2.71);

    cout << "\n--- Why if constexpr is Better ---" << endl;
    cout << "1. More readable code" << endl;
    cout << "2. Single function instead of multiple overloads" << endl;
    cout << "3. Easier to debug and maintain" << endl;
    cout << "4. Better compile-time error messages" << endl;

    cout << "\n--- Compilation Example ---" << endl;
    cout << "Note: Only the matching branch is compiled!" << endl;
    cout << "This means no compilation errors in unused branches" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：实现 describe(T)，按整数、浮点、字符串和其他类型返回描述文本。
任务 B：实现 valueOf(T)，传入指针时返回解引用值，传入普通值时直接返回。
验收条件：只实例化适用分支，不使用运行时 typeid。
参考答案：docs/solutions/cpp17.md - 19. if constexpr
*/
