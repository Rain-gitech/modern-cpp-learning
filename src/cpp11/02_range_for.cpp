/*
理论摘要：
- 范围 for 把 begin/end、比较、递增和解引用组成的遍历协议交给语言表达。
- auto 按值复制元素，auto& 修改元素，const auto& 只读且避免复制。
- 它适用于数组、标准容器以及能找到 begin/end 的用户类型。
- 遍历期间改变容器结构可能使迭代器失效；代理引用类型也需特别注意。
- 工程建议：简单遍历优先范围 for，需要位置或复杂控制时再显式使用迭代器。
详细理论：docs/theory/cpp11.md - 2. 范围 for
*/
#include <iostream>
#include <vector>
#include <map>
#include <string>

using namespace std;

int main() {
    cout << "=== C++11: Range-based for Loop ===" << endl;

    vector<int> numbers = {1, 2, 3, 4, 5};
    cout << "Vector elements: ";
    for (int num : numbers) {
        cout << num << " ";
    }
    cout << endl;

    cout << "Vector elements (by reference, modifying): ";
    for (int& num : numbers) {
        num *= 2;
        cout << num << " ";
    }
    cout << endl;

    cout << "Vector elements (const reference): ";
    for (const int& num : numbers) {
        cout << num << " ";
    }
    cout << endl;

    map<int, string> myMap = {{1, "one"}, {2, "two"}, {3, "three"}};
    cout << "Map elements: " << endl;
    for (const auto& pair : myMap) {
        cout << "  " << pair.first << " -> " << pair.second << endl;
    }

    cout << "C-style array: ";
    int arr[] = {10, 20, 30, 40, 50};
    for (int val : arr) {
        cout << val << " ";
    }
    cout << endl;

    cout << "Initializer list directly: ";
    for (int val : {100, 200, 300}) {
        cout << val << " ";
    }
    cout << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：使用范围 for 和 std::toupper，将 {"modern", "cpp"} 原地转换为大写。
任务 B：定义可统计复制次数的 Tracked，比较按值与 const auto& 遍历产生的复制次数。
验收条件：输出包含 MODERN CPP，引用遍历不复制元素。
参考答案：docs/solutions/cpp11.md - 2. 范围 for
*/
