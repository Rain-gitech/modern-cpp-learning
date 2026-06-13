/*
理论摘要：
- 移动语义把资源句柄从源对象转移给目标对象，避免昂贵的深复制。
- std::move 只把表达式转换为右值；实际资源转移由移动构造或移动赋值完成。
- moved-from 对象必须保持有效，可析构和重新赋值，但其具体值通常未指定。
- 移动构造标记 noexcept 有助于 vector 等容器在扩容时安全选择移动。
- 常见陷阱：对 const 对象使用 std::move 通常仍调用复制操作。
详细理论：docs/theory/cpp11.md - 5. 右值引用与移动语义
*/
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <cstring>

using namespace std;

class StringHolder {
public:
    StringHolder() : data(nullptr), size(0) {
        cout << "Default constructor" << endl;
    }

    StringHolder(const char* s) {
        size = strlen(s);
        data = new char[size + 1];
        std::memcpy(data, s, size + 1);
        cout << "Constructor: " << data << endl;
    }

    StringHolder(const StringHolder& other) {
        size = other.size;
        data = new char[size + 1];
        std::memcpy(data, other.data, size + 1);
        cout << "Copy constructor: " << data << endl;
    }

    StringHolder(StringHolder&& other) noexcept {
        data = other.data;
        size = other.size;
        other.data = nullptr;
        other.size = 0;
        cout << "Move constructor: " << (data ? data : "null") << endl;
    }

    StringHolder& operator=(const StringHolder& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new char[size + 1];
            std::memcpy(data, other.data, size + 1);
            cout << "Copy assignment: " << data << endl;
        }
        return *this;
    }

    StringHolder& operator=(StringHolder&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            size = other.size;
            other.data = nullptr;
            other.size = 0;
            cout << "Move assignment" << endl;
        }
        return *this;
    }

    ~StringHolder() {
        cout << "Destructor" << endl;
        delete[] data;
    }

    void print() const {
        if (data) cout << data << endl;
        else cout << "(empty)" << endl;
    }

private:
    char* data;
    size_t size;
};

StringHolder createTemp() {
    return StringHolder("Temporary object");
}


int main() {
    cout << "=== C++11: Rvalue References and Move Semantics ===" << endl;

    cout << "\n--- Lvalue vs Rvalue ---" << endl;
    int a = 10;
    int& lref = a;
    cout << "Lvalue reference: " << lref << endl;

    int&& rref = 20;
    cout << "Rvalue reference to literal: " << rref << endl;
    rref = 30;
    cout << "Modified rvalue reference: " << rref << endl;

    cout << "\n--- Move Constructor Demo ---" << endl;
    StringHolder s1("Hello");
    StringHolder s2 = move(s1);
    cout << "s1 after move: "; s1.print();
    cout << "s2 after move: "; s2.print();

    cout << "\n--- Move from Temporary ---" << endl;
    StringHolder s3 = createTemp();
    s3.print();

    cout << "\n--- Vector with Moves ---" << endl;
    vector<StringHolder> vec;
    vec.reserve(3);
    vec.push_back(StringHolder("First"));
    vec.push_back(StringHolder("Second"));
    vec.push_back(StringHolder("Third"));

    cout << "\n--- Cleanup ---" << endl;
    return 0;
}

/*
==================== 练习题 ====================
任务 A：为动态数组 Buffer 实现 Rule of Five，复制为深拷贝，移动后源对象大小为 0。
任务 B：观察 vector 扩容时复制与移动的选择，并比较移动构造有无 noexcept 的结果。
验收条件：复制对象互不影响，移动不重新分配数组，程序无资源泄漏。
参考答案：docs/solutions/cpp11.md - 5. 移动语义
*/
