/*
理论摘要：
- 初始化捕获允许闭包成员由任意表达式初始化，而非只能捕获现有同名变量。
- [p = std::move(p)] 可把 unique_ptr 等只移动资源的所有权转入闭包。
- 捕获右侧在创建闭包时求值，因此也可保存预计算结果。
- 引用初始化捕获仍只是别名，不会延长被引用对象生命周期。
- 异步和跨线程闭包必须额外检查捕获对象的寿命与线程安全。
详细理论：docs/theory/cpp14.md - 12. 初始化捕获
*/
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

int main() {
    cout << "=== C++14: Lambda Capture Expressions ===" << endl;

    cout << "\n--- Initialization Capture ---" << endl;
    int x = 10;
    auto lambda1 = [y = x + 5]() { cout << "y = " << y << endl; };
    x = 20;
    lambda1();

    auto lambda2 = [&ref = x]() {
        ref = 30;
        cout << "ref = " << ref << endl;
    };
    lambda2();
    cout << "x after lambda: " << x << endl;

    cout << "\n--- Move Capture ---" << endl;
    auto uptr = make_unique<string>("Hello from unique_ptr");
    cout << "Before move, uptr: " << (uptr ? *uptr : "null") << endl;

    auto lambda3 = [ptr = move(uptr)]() {
        if (ptr) cout << "Captured ptr: " << *ptr << endl;
    };
    cout << "After move, uptr: " << (uptr ? *uptr : "null") << endl;
    lambda3();

    cout << "\n--- Multiple Captures ---" << endl;
    int a = 1, b = 2;
    auto lambda4 = [x = a * 2, y = b * 3, &ref = a]() {
        cout << "x = " << x << ", y = " << y << ", ref = " << ref << endl;
        ref = 100;
    };
    lambda4();
    cout << "a after lambda: " << a << endl;

    cout << "\n--- Capture into Container ---" << endl;
    vector<int> source = {1, 2, 3, 4, 5};
    auto lambda5 = [vec = move(source)]() {
        cout << "Captured vector: ";
        for (int n : vec) cout << n << " ";
        cout << endl;
    };
    cout << "Source vector size after move: " << source.size() << endl;
    lambda5();

    cout << "\n--- Capture Expression in Mutable Lambda ---" << endl;
    auto lambda6 = [counter = 0]() mutable {
        counter++;
        cout << "Counter: " << counter << endl;
    };
    lambda6();
    lambda6();
    lambda6();

    cout << "\n--- Complex Initialization ---" << endl;
    auto lambda7 = [result = []() {
        int sum = 0;
        for (int i = 1; i <= 10; i++) sum += i;
        return sum;
    }()]() {
        cout << "Sum from 1 to 10: " << result << endl;
    };
    lambda7();

    return 0;
}

/*
==================== 练习题 ====================
任务 A：把 unique_ptr<string> 移动捕获进 Lambda，并证明外部指针已为空。
任务 B：创建 Lambda 时捕获预计算值 limit = base * factor，修改外部变量后结果仍为 30。
验收条件：资源只析构一次，预计算值不随外部变量变化。
参考答案：docs/solutions/cpp14.md - 12. 初始化捕获
*/
