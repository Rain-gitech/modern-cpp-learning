/*
理论摘要：
- Lambda 生成匿名闭包类型，捕获的数据成为闭包对象的状态。
- 按值捕获保存创建时的副本；按引用捕获只保存别名，不延长生命周期。
- mutable 允许修改闭包中的值副本，并不会自动修改外部变量。
- Lambda 适合算法策略和短回调，复杂或公开复用逻辑应考虑具名函数对象。
- 常见陷阱：被保存或异步执行的 Lambda 引用局部变量会产生悬空引用。
详细理论：docs/theory/cpp11.md - 3. Lambda
*/
#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

int main() {
    cout << "=== C++11: Lambda Expressions ===" << endl;

    auto hello = []() { cout << "Hello from Lambda!" << endl; };
    hello();

    auto add = [](int a, int b) { return a + b; };
    cout << "Add 5 + 3 = " << add(5, 3) << endl;

    int x = 10;
    auto captureValue = [x]() { cout << "Captured x (value): " << x << endl; };
    x = 20;
    captureValue();

    int y = 10;
    auto captureRef = [&y]() { cout << "Captured y (ref): " << y << endl; };
    y = 20;
    captureRef();

    int a = 1, b = 2, c = 3;
    auto implicitCapture = [=]() { cout << "Implicit capture all: " << a << ", " << b << ", " << c << endl; };
    implicitCapture();

    int counter = 0;
    auto mutableLambda = [counter]() mutable {
        counter++;
        cout << "Mutable lambda counter: " << counter << endl;
    };
    mutableLambda();
    mutableLambda();
    cout << "Original counter remains: " << counter << endl;

    vector<int> nums = {3, 1, 4, 1, 5, 9};
    cout << "Original vector: ";
    for (int n : nums) cout << n << " ";
    cout << endl;

    sort(nums.begin(), nums.end(), [](int a, int b) { return a > b; });
    cout << "Sorted descending: ";
    for (int n : nums) cout << n << " ";
    cout << endl;

    int threshold = 3;
    const auto count = count_if(nums.begin(), nums.end(), [threshold](int n) { return n > threshold; });
    cout << "Numbers > " << threshold << ": " << count << endl;

    function<int(int)> factorial = [&](int n) {
        return n <= 1 ? 1 : n * factorial(n - 1);
    };
    cout << "Factorial of 5: " << factorial(5) << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：使用 Lambda 将 {"bbb", "a", "cc"} 按长度升序排序，长度相同则按字典序排序。
任务 B：实现不使用全局变量的 makeCounter(int start)，每次调用返回递增值。
验收条件：排序结果为 a cc bbb，从 10 开始依次返回 11、12、13。
参考答案：docs/solutions/cpp11.md - 3. Lambda
*/
