/*
理论摘要：
- enum class 把枚举项限制在枚举作用域中，并禁止隐式转换为整数。
- 指定底层类型可以控制对象尺寸和 ABI，常用于协议字段和紧凑状态。
- 默认使用 enum class；只有兼容旧接口等明确理由才使用传统枚举。
- 标志枚举应提供受控位运算符，而不是在调用处散布 static_cast。
- 常见陷阱：传统枚举项进入外围作用域，容易冲突并参与意外算术。
详细理论：docs/theory/cpp11.md - 9. enum class
*/
#include <iostream>
#include <string>
#include <type_traits>

using namespace std;

namespace legacy_color {
enum OldColor { Red, Green, Blue };
}


namespace legacy_traffic_light {
enum OldTrafficLight { Red, Yellow, Green };
}

enum class NewColor { Red, Green, Blue };
enum class NewTrafficLight : char { Red = 'r', Yellow = 'y', Green = 'g' };

enum class Status : int {
    Success = 0,
    Warning = 1,
    Error = 2,
    Fatal = 3
};

std::string statusToString(Status s) {
    switch (s) {
        case Status::Success: return "Success";
        case Status::Warning: return "Warning";
        case Status::Error: return "Error";
        case Status::Fatal: return "Fatal";
        default: return "Unknown";
    }
}

template<typename E>
constexpr typename std::underlying_type<E>::type toUnderlying(E e) noexcept {
    return static_cast<typename std::underlying_type<E>::type>(e);
}

int main() {
    cout << "=== C++11: Strongly Typed Enums (enum class) ===" << endl;

    cout << "\n--- Problems with Traditional Enums ---" << endl;
    cout << "OldColor::Red = " << legacy_color::Red << endl;
    cout << "OldColor::Green = " << legacy_color::Green << endl;
    cout << "Note: Can't distinguish OldColor::Red from OldTrafficLight::Red" << endl;
    int implicit = legacy_color::Red;
    cout << "Implicit conversion to int: " << implicit << endl;

    cout << "\n--- enum class Advantages ---" << endl;
    NewColor color = NewColor::Red;
    NewTrafficLight light = NewTrafficLight::Green;
    cout << "NewColor::Red and NewTrafficLight::Green are distinct types" << endl;
    cout << "Traffic light value: " << static_cast<char>(light) << endl;

    cout << "\n--- No Implicit Conversion ---" << endl;
    cout << "Can't assign enum class to int directly" << endl;
    int explicitVal = static_cast<int>(NewColor::Blue);
    cout << "Explicit cast NewColor::Blue to int: " << explicitVal << endl;

    cout << "\n--- Specified Underlying Type ---" << endl;
    cout << "NewTrafficLight::Green underlying value: "
         << static_cast<char>(NewTrafficLight::Green) << endl;
    cout << "Size of NewTrafficLight: " << sizeof(NewTrafficLight) << " byte" << endl;

    cout << "\n--- Status Example ---" << endl;
    Status s1 = Status::Success;
    Status s2 = Status::Error;
    cout << "Status::Success -> " << statusToString(s1) << endl;
    cout << "Status::Error -> " << statusToString(s2) << endl;

    cout << "\n--- Underlying Type Helper ---" << endl;
    cout << "Status::Fatal underlying value: " << toUnderlying(Status::Fatal) << endl;

    cout << "\n--- Comparison ---" << endl;
    if (color == NewColor::Red) {
        cout << "Color is Red" << endl;
    }

    return 0;
}

/*
==================== 练习题 ====================
任务 A：定义底层类型为 std::uint8_t 的 Status 强类型枚举，包含 ok、busy、error。
任务 B：实现 C++11 兼容的泛型 toUnderlying(E)，验证 Status::error 的底层值为 2。
验收条件：Status 不可隐式转换为整数，两个任务均按 C++11 编译。
参考答案：docs/solutions/cpp11.md - 9. enum class
*/
