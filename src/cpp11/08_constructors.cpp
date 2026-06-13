/*
理论摘要：
- 委托构造让一个构造函数复用同类另一个构造函数，集中维护不变量。
- 目标构造函数先完成对象初始化，随后才执行委托者函数体。
- using Base::Base 可继承基类构造接口，减少机械转发代码。
- 派生类有额外不变量时，不应无条件暴露基类的全部构造方式。
- 常见陷阱：声明自定义构造函数后，默认构造函数可能不再隐式生成。
详细理论：docs/theory/cpp11.md - 8. 委托构造与继承构造
*/
#include <iostream>
#include <string>

using namespace std;

class Base {
public:
    Base() : x(0), y(0) { cout << "Base default constructor" << endl; }
    Base(int x) : x(x), y(0) { cout << "Base(int x): " << x << endl; }
    Base(int x, int y) : x(x), y(y) { cout << "Base(int x, int y): " << x << ", " << y << endl; }
    virtual ~Base() = default;
protected:
    int x, y;
};

class Derived : public Base {
public:
    using Base::Base;
    Derived() = default;
    Derived(const string& s) : Base(), name(s) {
        cout << "Derived(string): " << s << endl;
    }
private:
    string name;
};

class Delegating {
public:
    Delegating() : Delegating(0) { cout << "Delegating() delegated" << endl; }
    Delegating(int x) : Delegating(x, 0.0) { cout << "Delegating(int x) delegated" << endl; }
    Delegating(int x, double y) : x(x), y(y) {
        cout << "Delegating(int x, double y): " << x << ", " << y << endl;
    }
private:
    int x;
    double y;
};

class ComplexInit {
public:
    ComplexInit(int a, int b) { init(a, b, "default"); }
    ComplexInit(int a, int b, const string& label) { init(a, b, label); }
private:
    void init(int a, int b, const string& label) {
        cout << "ComplexInit initialized: a=" << a << ", b=" << b << ", label=" << label << endl;
    }
};

int main() {
    cout << "=== C++11: Delegating and Inheriting Constructors ===" << endl;

    cout << "\n--- Delegating Constructors ---" << endl;
    cout << "Creating Delegating d1: " << endl;
    Delegating d1;

    cout << "\nCreating Delegating d2(10): " << endl;
    Delegating d2(10);

    cout << "\nCreating Delegating d3(20, 3.14): " << endl;
    Delegating d3(20, 3.14);

    cout << "\n--- Inheriting Constructors ---" << endl;
    cout << "Creating Derived with Base(): " << endl;
    Derived derived1;

    cout << "\nCreating Derived with Base(42): " << endl;
    Derived derived2(42);

    cout << "\nCreating Derived with Base(10, 20): " << endl;
    Derived derived3(10, 20);

    cout << "\nCreating Derived with its own constructor: " << endl;
    Derived derived4("hello");

    cout << "\n--- Common Initialization Pattern ---" << endl;
    ComplexInit ci1(1, 2);
    ComplexInit ci2(3, 4, "custom");

    return 0;
}

/*
==================== 练习题 ====================
任务 A：使用委托构造集中 Connection 的初始化，默认主机为 localhost、端口为 80。
任务 B：让 AdminUser 继承 User(string, int) 的构造函数，同时保留默认构造。
验收条件：所有构造路径完整初始化，没有重复赋值逻辑。
参考答案：docs/solutions/cpp11.md - 8. 构造函数
*/
