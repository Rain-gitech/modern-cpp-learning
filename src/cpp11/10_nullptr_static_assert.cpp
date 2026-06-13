/*
理论摘要：
- nullptr 的类型是 std::nullptr_t，可转换为指针但不会作为普通整数参与重载。
- 它取代 0/NULL，消除整数重载与指针重载之间的歧义。
- static_assert 在编译期验证模板要求、布局假设和常量算法结果。
- 运行时输入仍需普通验证，static_assert 只能使用编译期可知条件。
- 工程规则：现代 C++ 空指针统一使用 nullptr。
详细理论：docs/theory/cpp11.md - 10. nullptr 与 static_assert
*/
#include <iostream>
#include <cstddef>

using namespace std;

void func(int) { cout << "func(int) called" << endl; }
void func(char*) { cout << "func(char*) called" << endl; }

template<int N>
class Array {
    static_assert(N > 0, "Array size must be positive");
public:
    int data[N];
};

template<typename T>
class TypeCheck {
    static_assert(sizeof(T) >= 4, "Type size must be at least 4 bytes");
};

constexpr int computeSize(int x) { return x * 2; }
static_assert(computeSize(5) == 10, "computeSize(5) should be 10");

int main() {
    cout << "=== C++11: nullptr and static_assert ===" << endl;

    cout << "\n--- nullptr vs NULL ---" << endl;
    char* p1 = nullptr;
    if (p1 == nullptr) {
        cout << "p1 is nullptr" << endl;
    }

    char* p2 = NULL;
    if (p2 == NULL) {
        cout << "p2 is NULL" << endl;
    }

    cout << "\n--- nullptr Type Safety ---" << endl;
    func(0);
    func(nullptr);

    cout << "\n--- nullptr with nullptr_t ---" << endl;
    nullptr_t np = nullptr;
    int* ip = np;
    double* dp = np;
    cout << "nullptr_t can be assigned to any pointer type: "
         << boolalpha << (ip == nullptr && dp == nullptr) << endl;

    cout << "\n--- static_assert Compile-time Checks ---" << endl;
    static_assert(sizeof(int) >= 4, "int should be at least 4 bytes");
    static_assert(sizeof(char) == 1, "char should be 1 byte");
    cout << "Basic type size checks passed" << endl;

    cout << "\n--- static_assert in Templates ---" << endl;
    Array<5> arr5;
    arr5.data[0] = 5;
    cout << "Array<5> created successfully, first value: " << arr5.data[0] << endl;

    TypeCheck<int> tcInt;
    TypeCheck<double> tcDouble;
    cout << "Type checks for int and double passed: "
         << sizeof(tcInt) << ", " << sizeof(tcDouble) << endl;

    cout << "\n--- constexpr with static_assert ---" << endl;
    static_assert(computeSize(10) == 20, "computeSize(10) should be 20");
    cout << "constexpr function in static_assert works" << endl;

    cout << "\n--- Compilation Error Examples ---" << endl;
    cout << "Uncomment these to see compilation errors:" << endl;
    cout << "// Array<0> arr0;  // Error: Array size must be positive" << endl;
    cout << "// TypeCheck<char> tcChar;  // Error: Type size too small" << endl;
    cout << "// static_assert(1 == 0, \"This will fail\");" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：定义整数与指针重载，比较传入 0 和 nullptr 时的重载选择。
任务 B：定义 FixedBuffer<T, N>，在编译期要求 N > 0 且 sizeof(T) >= 4。
验收条件：输出分别为 int 和 pointer；实例化 FixedBuffer<char, 0> 时编译失败。
参考答案：docs/solutions/cpp11.md - 10. nullptr 与 static_assert
*/
