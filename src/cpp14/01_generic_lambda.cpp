/*
理论摘要：
- Lambda 参数写 auto 时，闭包的 operator() 本质上成为函数模板。
- 每个 auto 参数独立推导，不要求多个参数具有相同类型。
- 泛型 Lambda 适合局部、短小的泛型策略和算法适配器。
- 公开复用或约束复杂的逻辑通常更适合具名函数对象或函数模板。
- 常见陷阱：C++14 缺少 concepts，错误往往推迟到模板实例化位置。
详细理论：docs/theory/cpp14.md - 11. 泛型 Lambda
*/
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

int main() {
    cout << "=== C++14: Generic Lambda ===" << endl;

    auto add = [](auto a, auto b) { return a + b; };
    cout << "add(5, 3) = " << add(5, 3) << endl;
    cout << "add(3.14, 2.71) = " << add(3.14, 2.71) << endl;
    cout << "add(string(\"Hello \"), string(\"World!\")) = " << add(string("Hello "), string("World!")) << endl;

    auto print = [](const auto& container) {
        for (const auto& item : container) {
            cout << item << " ";
        }
        cout << endl;
    };

    vector<int> nums = {1, 2, 3, 4, 5};
    cout << "Vector: ";
    print(nums);

    vector<string> strs = {"apple", "banana", "cherry"};
    cout << "Strings: ";
    print(strs);

    auto greaterThan = [](auto threshold) {
        return [threshold](auto value) {
            return value > threshold;
        };
    };

    auto greaterThan5 = greaterThan(5);
    cout << "greaterThan5(10): " << (greaterThan5(10) ? "true" : "false") << endl;
    cout << "greaterThan5(3): " << (greaterThan5(3) ? "true" : "false") << endl;

    auto greaterThan3 = greaterThan(3.0);
    cout << "greaterThan3(5.5): " << (greaterThan3(5.5) ? "true" : "false") << endl;

    auto maxValue = [](auto a, auto b) {
        return a > b ? a : b;
    };
    cout << "max(42, 100): " << maxValue(42, 100) << endl;
    cout << "max(3.14, 2.71): " << maxValue(3.14, 2.71) << endl;

    auto multiplyBy = [](auto factor) {
        return [factor](auto value) {
            return value * factor;
        };
    };

    auto doubleIt = multiplyBy(2);
    auto tripleIt = multiplyBy(3);
    cout << "doubleIt(5): " << doubleIt(5) << endl;
    cout << "tripleIt(5): " << tripleIt(5) << endl;

    vector<double> prices = {10.5, 20.0, 15.75, 30.25};
    cout << "Original prices: ";
    print(prices);

    double discount = 0.9;
    auto applyDiscount = [discount](auto& price) { price *= discount; };
    for_each(prices.begin(), prices.end(), applyDiscount);
    cout << "Prices after 10% discount: ";
    print(prices);

    return 0;
}

/*
==================== 练习题 ====================
任务 A：实现可处理整数、浮点和字符串的泛型 combine Lambda。
任务 B：实现按空格输出任意顺序容器的 printContainer Lambda。
验收条件：数值和字符串组合结果正确，打印器通过常量引用避免复制容器。
参考答案：docs/solutions/cpp14.md - 11. 泛型 Lambda
*/
