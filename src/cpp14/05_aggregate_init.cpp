/*
理论摘要：
- 聚合类型可按成员声明顺序直接使用花括号初始化，适合简单数据对象。
- C++14 允许聚合具有默认成员初始化器，未提供成员可使用默认值。
- 花括号初始化会拒绝窄化转换，有助于尽早发现数据损失。
- 聚合的精确定义随标准演进，不能仅凭“它是 struct”判断。
- 版本边界：带基类的聚合初始化属于 C++17，而非 C++14。
详细理论：docs/theory/cpp14.md - 15. 聚合初始化增强
*/
#include <iostream>
#include <string>
#include <array>
#include <vector>

using namespace std;

struct Point {
    int x;
    int y;
};

struct Rectangle {
    Point topLeft;
    Point bottomRight;
    string color;
};

struct Aggregate {
    int x;
    int y = 42;
    string z = "default";
};

struct Nested {
    int id;
    Point location;
    vector<string> tags;
};

struct Person {
    string name;
    int age;
    struct Address {
        string street;
        string city;
        int zip;
    } address;
};

int main() {
    cout << "=== C++14: Aggregate Initialization Enhancements ===" << endl;

    cout << "\n--- Basic Aggregate ---" << endl;
    Point p1 = {10, 20};
    cout << "p1: (" << p1.x << ", " << p1.y << ")" << endl;

    Point p2{30, 40};
    cout << "p2: (" << p2.x << ", " << p2.y << ")" << endl;

    cout << "\n--- Nested Aggregates ---" << endl;
    Rectangle rect1 = {{0, 0}, {100, 200}, "red"};
    cout << "rect1: topLeft=(" << rect1.topLeft.x << ", " << rect1.topLeft.y << "), ";
    cout << "bottomRight=(" << rect1.bottomRight.x << ", " << rect1.bottomRight.y << "), ";
    cout << "color=" << rect1.color << endl;

    Rectangle rect2{{50, 50}, {150, 150}, "blue"};
    cout << "rect2: " << rect2.color << endl;

    cout << "\n--- Aggregate with Default Member Initializers ---" << endl;
    Aggregate a1{10};
    cout << "a1: x=" << a1.x << ", y=" << a1.y << ", z=" << a1.z << endl;

    Aggregate a2{20, 100};
    cout << "a2: x=" << a2.x << ", y=" << a2.y << ", z=" << a2.z << endl;

    Aggregate a3{30, 200, "custom"};
    cout << "a3: x=" << a3.x << ", y=" << a3.y << ", z=" << a3.z << endl;

    cout << "\n--- Aggregate with Containers ---" << endl;
    Nested n1{1, {100, 200}, {"tag1", "tag2", "tag3"}};
    cout << "n1: id=" << n1.id << ", location=(" << n1.location.x << ", " << n1.location.y << "), tags: ";
    for (const auto& tag : n1.tags) cout << tag << " ";
    cout << endl;

    cout << "\n--- Nested Anonymous Struct ---" << endl;
    Person person{"Alice", 30, {"123 Main St", "New York", 10001}};
    cout << "person: name=" << person.name << ", age=" << person.age << endl;
    cout << "address: " << person.address.street << ", " << person.address.city << " " << person.address.zip << endl;

    cout << "\n--- Array Aggregate ---" << endl;
    array<int, 5> arr1 = {1, 2, 3, 4, 5};
    cout << "array: ";
    for (int n : arr1) cout << n << " ";
    cout << endl;

    array<int, 5> arr2{10, 20, 30};
    cout << "partial array: ";
    for (int n : arr2) cout << n << " ";
    cout << endl;

    cout << "\n--- C++14: Extended Aggregate Initialization ---" << endl;
    cout << "C++14 allows default member initializers in aggregates." << endl;
    cout << "Aggregate base classes are introduced in C++17." << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：定义带默认端口 8080 和超时 30 的 ServerConfig，只显式初始化主机名。
任务 B：定义包含两个 Point 和颜色的 Rectangle，使用嵌套花括号初始化。
验收条件：未提供成员取得默认值，类型中没有用户提供的构造函数。
参考答案：docs/solutions/cpp14.md - 15. 聚合初始化
*/
