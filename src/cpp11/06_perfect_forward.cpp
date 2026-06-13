/*
理论摘要：
- 可变参数模板允许模板接收任意数量和类型的参数。
- 参与推导的 T&& 是转发引用，可结合引用折叠同时接受左值和右值。
- std::forward<T> 根据 T 的推导结果恢复调用方原始值类别。
- 完美转发适合工厂和包装器，但万能引用会增加重载和错误信息复杂度。
- 常见陷阱：无条件 std::move 会把调用方左值错误地当作可被移动对象。
详细理论：docs/theory/cpp11.md - 6. 完美转发与可变参数模板
*/
#include <iostream>
#include <utility>
#include <string>

using namespace std;

void process(int& x) { cout << "Processing lvalue: " << x << endl; }
void process(int&& x) { cout << "Processing rvalue: " << x << endl; }

template<typename T>
void wrapper(T&& arg) {
    process(forward<T>(arg));
}


void print() { cout << endl; }

template<typename T, typename... Args>
void print(T first, Args... args) {
    cout << first << " ";
    print(args...);
}

template<typename... Args>
void printWithSize(Args... args) {
    cout << "Number of arguments: " << sizeof...(args) << ", Values: ";
    print(args...);
}

class MyClass {
public:
    MyClass() { cout << "MyClass default constructor" << endl; }
    MyClass(const MyClass&) { cout << "MyClass copy constructor" << endl; }
    MyClass(MyClass&&) noexcept { cout << "MyClass move constructor" << endl; }
};

template<typename T, typename... Args>
T create(Args&&... args) {
    return T(forward<Args>(args)...);
}

int main() {
    cout << "=== C++11: Perfect Forwarding and Variadic Templates ===" << endl;

    cout << "\n--- Perfect Forwarding ---" << endl;
    int a = 42;
    wrapper(a);
    wrapper(100);

    cout << "\n--- Variadic Templates ---" << endl;
    print(1, 2.5, "hello", 'a');
    printWithSize(10, 20, 30);
    printWithSize("one", "two");

    cout << "\n--- Perfect Forwarding with Variadic Templates ---" << endl;
    cout << "Creating with copy: ";
    MyClass obj1;
    MyClass obj2 = create<MyClass>(obj1);

    cout << "Creating with move: ";
    MyClass obj3 = create<MyClass>(move(obj1));

    cout << "Creating default: ";
    MyClass obj4 = create<MyClass>();

    return 0;
}

/*
==================== 练习题 ====================
任务 A：实现简化版 makeUnique<T>(Args&&...)，使用 std::forward 构造目标对象。
任务 B：实现 append(vector<T>&, Args&&...)，将参数原样转发给 emplace_back。
验收条件：左值和右值的值类别均被保留，没有不必要复制。
参考答案：docs/solutions/cpp11.md - 6. 完美转发
*/
