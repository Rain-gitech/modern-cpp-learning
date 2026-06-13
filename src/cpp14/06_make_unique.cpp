/*
理论摘要：
- make_unique 把对象构造与 unique_ptr 所有权建立放在同一表达式中。
- 类型只写一次，异常安全边界清晰，并避免暴露裸 new。
- 它支持单对象和未知边界数组，也能创建派生对象后返回基类 unique_ptr。
- 自定义删除器、特殊分配或非公开构造可能需要直接构造 unique_ptr。
- unique_ptr 不可复制，所有权转移必须显式移动。
详细理论：docs/theory/cpp14.md - 16. std::make_unique
*/
#include <iostream>
#include <memory>
#include <vector>
#include <string>

using namespace std;

class MyClass {
public:
    MyClass() : id(0) { cout << "MyClass default constructor" << endl; }
    MyClass(int id) : id(id) { cout << "MyClass(" << id << ")" << endl; }
    MyClass(const string& name, int id) : name(name), id(id) {
        cout << "MyClass(\"" << name << "\", " << id << ")" << endl;
    }
    ~MyClass() { cout << "MyClass destructor: " << (name.empty() ? to_string(id) : name) << endl; }
    void greet() const {
        cout << "Hello from MyClass " << (name.empty() ? to_string(id) : name) << endl;
    }
private:
    string name;
    int id;
};

void processUniquePtr(unique_ptr<MyClass> ptr) {
    cout << "Processing unique_ptr..." << endl;
    ptr->greet();
}


unique_ptr<MyClass> createMyClass(int id) {
    return make_unique<MyClass>(id);
}

int main() {
    cout << "=== C++14: std::make_unique ===" << endl;

    cout << "\n--- make_unique vs new ---" << endl;
    {
        cout << "Using new:" << endl;
        unique_ptr<MyClass> ptr1(new MyClass(1));
        ptr1->greet();
    }

    {
        cout << "\nUsing make_unique:" << endl;
        auto ptr2 = make_unique<MyClass>(2);
        ptr2->greet();
    }

    cout << "\n--- make_unique with Multiple Arguments ---" << endl;
    {
        auto ptr = make_unique<MyClass>("Alice", 100);
        ptr->greet();
    }

    cout << "\n--- make_unique for Arrays ---" << endl;
    {
        cout << "Creating array of 3 MyClass objects:" << endl;
        auto arr = make_unique<MyClass[]>(3);
        cout << "Array created, accessing elements:" << endl;
        arr[0].greet();
        arr[1].greet();
        arr[2].greet();
    }

    cout << "\n--- make_unique and make_shared Consistency ---" << endl;
    {
        auto uptr = make_unique<MyClass>(42);
        auto sptr = make_shared<MyClass>(43);
        cout << "unique_ptr and shared_ptr created with similar syntax" << endl;
    }

    cout << "\n--- Passing to Functions ---" << endl;
    {
        auto ptr = make_unique<MyClass>(10);
        processUniquePtr(move(ptr));
        cout << "After move, ptr is: " << (ptr ? "not null" : "null") << endl;
    }

    cout << "\n--- Returning from Functions ---" << endl;
    {
        auto ptr = createMyClass(20);
        ptr->greet();
    }

    cout << "\n--- Container of unique_ptr ---" << endl;
    {
        vector<unique_ptr<MyClass>> vec;
        vec.push_back(make_unique<MyClass>(101));
        vec.push_back(make_unique<MyClass>(102));
        vec.push_back(make_unique<MyClass>(103));

        cout << "Vector of unique_ptr:" << endl;
        for (const auto& ptr : vec) {
            ptr->greet();
        }
    }

    cout << "\n--- Why make_unique is Better ---" << endl;
    cout << "1. Exception safety: No memory leak if constructor throws" << endl;
    cout << "2. No need for new keyword" << endl;
    cout << "3. Consistent with make_shared" << endl;
    cout << "4. Cleaner code" << endl;

    cout << "\n--- Compilation Error Examples ---" << endl;
    cout << "These were not allowed before C++14:" << endl;
    cout << "// auto ptr = make_unique<MyClass>();  // C++11 didn't have make_unique" << endl;
    cout << "// Need to use: unique_ptr<MyClass> ptr(new MyClass());" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：定义多态 Shape 和 Circle，工厂返回 unique_ptr<Shape>。
任务 B：使用 make_unique<int[]>(5) 创建数组并填入平方数。
验收条件：基类析构为虚函数，无裸 new/delete，数组输出 0 1 4 9 16。
参考答案：docs/solutions/cpp14.md - 16. make_unique
*/
