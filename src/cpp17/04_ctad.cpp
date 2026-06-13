/*
理论摘要：
- CTAD 根据构造参数推导类模板实参，使类模板获得类似函数模板的调用体验。
- 编译器可从构造函数生成隐式候选，也可使用显式 deduction guide。
- 推导指引只参与类型推导，不是普通函数，也不产生运行时代码。
- 构造函数已能自然表达类型关系时，不必额外编写推导指引。
- 常见陷阱：花括号和 initializer_list 可能改变推导结果。
详细理论：docs/theory/cpp17.md - 21. 类模板参数推导（CTAD）
*/
#include <iostream>
#include <vector>
#include <utility>
#include <tuple>
#include <string>
#include <memory>

using namespace std;

template<typename T>
class Box {
public:
    Box(T value) : value(value) {}
    T getValue() const { return value; }
private:
    T value;
};

template<typename T>
Box(T) -> Box<T>;

template<typename T1, typename T2>
class Pair {
public:
    Pair(T1 first, T2 second) : first(first), second(second) {}
    T1 getFirst() const { return first; }
    T2 getSecond() const { return second; }
private:
    T1 first;
    T2 second;
};

template<typename T>
class Wrapper {
public:
    Wrapper(T val) : value(val) {}
    Wrapper(std::initializer_list<T> list) {
        for (const auto& item : list) {
            value = item;
        }
    }
    T getValue() const { return value; }
private:
    T value;
};

template<typename T>
Wrapper(std::initializer_list<T>) -> Wrapper<T>;

template<typename T, size_t N>
class MyArray {
public:
    MyArray(const T (&arr)[N]) {
        for (size_t i = 0; i < N; ++i) {
            data[i] = arr[i];
        }
    }
    T& operator[](size_t i) { return data[i]; }
    const T& operator[](size_t i) const { return data[i]; }
private:
    T data[N];
};

template<typename T, size_t N>
MyArray(const T (&)[N]) -> MyArray<T, N>;

int main() {
    cout << "=== C++17: Class Template Argument Deduction (CTAD) ===" << endl;

    cout << "\n--- Basic CTAD with std::pair ---" << endl;
    pair p1(10, "hello");
    cout << "pair p1: " << p1.first << ", " << p1.second << endl;
    cout << "Type: pair<int, const char*>" << endl;

    pair p2(3.14, string("world"));
    cout << "pair p2: " << p2.first << ", " << p2.second << endl;
    cout << "Type: pair<double, string>" << endl;

    cout << "\n--- Basic CTAD with std::tuple ---" << endl;
    tuple t1(1, 2.5, "three");
    cout << "tuple t1: " << get<0>(t1) << ", " << get<1>(t1) << ", " << get<2>(t1) << endl;

    cout << "\n--- Basic CTAD with std::vector ---" << endl;
    vector v1{1, 2, 3, 4, 5};
    cout << "vector v1: ";
    for (int n : v1) cout << n << " ";
    cout << endl;
    cout << "Type: vector<int>" << endl;

    vector v2{string("a"), string("b"), string("c")};
    cout << "vector v2: ";
    for (const auto& s : v2) cout << s << " ";
    cout << endl;
    cout << "Type: vector<string>" << endl;

    cout << "\n--- Custom Class with Deduction Guide ---" << endl;
    Box box1(42);
    cout << "Box box1: " << box1.getValue() << endl;
    cout << "Type: Box<int>" << endl;

    Box box2(string("Hello CTAD"));
    cout << "Box box2: " << box2.getValue() << endl;
    cout << "Type: Box<string>" << endl;

    cout << "\n--- Custom Pair Class ---" << endl;
    Pair pair1(100, "custom");
    cout << "Pair pair1: " << pair1.getFirst() << ", " << pair1.getSecond() << endl;

    cout << "\n--- Wrapper with Initializer List ---" << endl;
    Wrapper wrapper1{1, 2, 3, 4, 5};
    cout << "Wrapper wrapper1: " << wrapper1.getValue() << endl;
    cout << "Type: Wrapper<int>" << endl;

    cout << "\n--- MyArray with CTAD ---" << endl;
    int arr[] = {10, 20, 30, 40, 50};
    MyArray myArr(arr);
    cout << "MyArray: ";
    for (size_t i = 0; i < 5; ++i) cout << myArr[i] << " ";
    cout << endl;
    cout << "Type: MyArray<int, 5>" << endl;

    cout << "\n--- std::make_unique without CTAD ---" << endl;
    auto uptr1 = make_unique<int>(42);
    cout << "make_unique: " << *uptr1 << endl;

    cout << "\n--- Comparison with C++11/14 ---" << endl;
    cout << "Before C++17:" << endl;
    cout << "  pair<int, string> oldP(10, \"hello\");" << endl;
    cout << "  vector<int> oldV{1, 2, 3};" << endl;
    cout << "  Box<int> oldBox(42);" << endl;

    cout << "\nWith C++17:" << endl;
    cout << "  pair p(10, \"hello\");" << endl;
    cout << "  vector v{1, 2, 3};" << endl;
    cout << "  Box box(42);" << endl;

    cout << "\n--- Benefits of CTAD ---" << endl;
    cout << "1. Less typing" << endl;
    cout << "2. Cleaner code" << endl;
    cout << "3. Similar to function template deduction" << endl;
    cout << "4. Deduction guides for custom types" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：定义 Box<T>，使 Box box(42) 自动推导为 Box<int>。
任务 B：定义 Range<Iterator> 及推导指引，使迭代器区间可直接构造。
验收条件：变量声明不显式写模板实参，并用 static_assert 验证推导类型。
参考答案：docs/solutions/cpp17.md - 21. CTAD
*/
