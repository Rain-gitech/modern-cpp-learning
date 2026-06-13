/*
理论摘要：
- 结构化绑定为数组、pair、tuple 或类对象的组成部分创建局部名称。
- auto 创建副本，auto& 绑定原对象，const auto& 避免复制并提供只读访问。
- 编译器会创建隐藏绑定对象，实际模型比“简单引用别名”更细致。
- 遍历 map 时 key 通常是 const，只能修改 value。
- 常见陷阱：按值绑定后修改的是副本，不会改变原对象。
详细理论：docs/theory/cpp17.md - 18. 结构化绑定
*/
#include <iostream>
#include <tuple>
#include <map>
#include <string>
#include <array>

using namespace std;

struct Point {
    int x;
    int y;
};

struct Person {
    string name;
    int age;
    double height;
};

tuple<int, double, string> getTuple() {
    return make_tuple(42, 3.14, "Hello");
}


pair<int, string> getPair() {
    return {100, "World"};
}

Point getPoint() {
    return {10, 20};
}

Person getPerson() {
    return {"Alice", 30, 1.65};
}

int main() {
    cout << "=== C++17: Structured Bindings ===" << endl;

    cout << "\n--- Binding to Tuple ---" << endl;
    auto [i, d, s] = getTuple();
    cout << "i = " << i << ", d = " << d << ", s = " << s << endl;

    cout << "\n--- Binding to Pair ---" << endl;
    auto [key, value] = getPair();
    cout << "key = " << key << ", value = " << value << endl;

    cout << "\n--- Binding to Struct ---" << endl;
    auto [px, py] = getPoint();
    cout << "Point: x=" << px << ", y=" << py << endl;

    auto [name, age, height] = getPerson();
    cout << "Person: " << name << ", " << age << " years old, " << height << "m" << endl;

    cout << "\n--- Binding to Array ---" << endl;
    array<int, 3> arr = {1, 2, 3};
    auto [a, b, c] = arr;
    cout << "Array: " << a << ", " << b << ", " << c << endl;

    cout << "\n--- Ignoring Elements with _ ---" << endl;
    auto [onlyInt, _, onlyString] = getTuple();
    cout << "onlyInt = " << onlyInt << ", onlyString = " << onlyString << endl;

    cout << "\n--- Reference Bindings ---" << endl;
    Point p{50, 60};
    auto& [rx, ry] = p;
    rx = 100;
    ry = 200;
    cout << "Modified Point: x=" << p.x << ", y=" << p.y << endl;

    cout << "\n--- const Reference Bindings ---" << endl;
    const Point cp{70, 80};
    const auto& [crx, cry] = cp;
    cout << "const Point: x=" << crx << ", y=" << cry << endl;

    cout << "\n--- Iterating over Map ---" << endl;
    map<int, string> myMap = {{1, "one"}, {2, "two"}, {3, "three"}};
    for (const auto& [k, v] : myMap) {
        cout << "  " << k << " -> " << v << endl;
    }

    cout << "\n--- Modifying via Bindings ---" << endl;
    tuple<int, string> t{1, "original"};
    auto& [modI, modS] = t;
    modI = 100;
    modS = "modified";
    cout << "Modified tuple: (" << get<0>(t) << ", " << get<1>(t) << ")" << endl;

    cout << "\n--- Comparison with C++11/14 ---" << endl;
    cout << "Before C++17:" << endl;
    auto oldTuple = getTuple();
    int oldI = get<0>(oldTuple);
    double oldD = get<1>(oldTuple);
    string oldS = get<2>(oldTuple);
    cout << "  i=" << oldI << ", d=" << oldD << ", s=" << oldS << endl;

    cout << "With C++17:" << endl;
    auto [newI, newD, newS] = getTuple();
    cout << "  i=" << newI << ", d=" << newD << ", s=" << newS << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：使用结构化绑定遍历 map<string, int>，将每个 value 加 1，且不复制键值对。
任务 B：编写返回 tuple<bool, int, string> 的解析函数，并用结构化绑定接收结果。
验收条件：原 map 被修改，解析结果三个字段均可直接使用。
参考答案：docs/solutions/cpp17.md - 18. 结构化绑定
*/
