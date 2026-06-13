/*
理论摘要：
- inline 变量允许头文件在多个翻译单元中包含等价定义，并表示同一实体。
- 它解决 ODR 与链接问题，不意味着编译器会执行性能上的“内联”。
- inline constexpr 适合头文件级不可变配置和常量。
- 多个定义必须等价；动态初始化和线程安全不会自动得到解决。
- 工程建议：即使可用 inline，也应谨慎引入全局可变状态。
详细理论：docs/theory/cpp17.md - 22. inline 变量
*/
#include <iostream>
#include <string>

using namespace std;

struct Constants {
    inline static const double PI = 3.141592653589793;
    inline static const double E = 2.718281828459045;
    inline static const string VERSION = "1.0.0";
    inline static int counter = 0;
};

inline int globalCounter = 0;

inline void incrementCounter() {
    globalCounter++;
    Constants::counter++;
}


class Singleton {
public:
    static Singleton& getInstance() {
        static Singleton instance;
        return instance;
    }
    void doSomething() {
        cout << "Singleton doing something" << endl;
    }
private:
    Singleton() { cout << "Singleton constructed" << endl; }
    ~Singleton() { cout << "Singleton destroyed" << endl; }
};

inline Singleton& globalSingleton = Singleton::getInstance();

template<typename T>
struct TypeTraits {
    inline static const bool isIntegral = false;
    inline static const bool isFloatingPoint = false;
};

template<>
struct TypeTraits<int> {
    inline static const bool isIntegral = true;
    inline static const bool isFloatingPoint = false;
};

template<>
struct TypeTraits<double> {
    inline static const bool isIntegral = false;
    inline static const bool isFloatingPoint = true;
};

inline namespace config {
    inline const int MAX_CONNECTIONS = 100;
    inline const string APP_NAME = "MyApp";
}

inline constexpr int computeFactorial(int n) {
    return n <= 1 ? 1 : n * computeFactorial(n - 1);
}

inline constexpr int FACTORIAL_5 = computeFactorial(5);

int main() {
    cout << "=== C++17: Inline Variables ===" << endl;

    cout << "\n--- Inline Static Members ---" << endl;
    cout << "Constants::PI = " << Constants::PI << endl;
    cout << "Constants::E = " << Constants::E << endl;
    cout << "Constants::VERSION = " << Constants::VERSION << endl;
    cout << "Constants::counter initial = " << Constants::counter << endl;

    cout << "\n--- Global Inline Variable ---" << endl;
    cout << "globalCounter initial = " << globalCounter << endl;
    incrementCounter();
    incrementCounter();
    cout << "globalCounter after increments = " << globalCounter << endl;
    cout << "Constants::counter after increments = " << Constants::counter << endl;

    cout << "\n--- Singleton with Inline Variable ---" << endl;
    cout << "Accessing globalSingleton..." << endl;
    globalSingleton.doSomething();

    cout << "\n--- Variable Templates with Inline ---" << endl;
    cout << "TypeTraits<int>::isIntegral = " << boolalpha << TypeTraits<int>::isIntegral << endl;
    cout << "TypeTraits<int>::isFloatingPoint = " << TypeTraits<int>::isFloatingPoint << endl;
    cout << "TypeTraits<double>::isIntegral = " << TypeTraits<double>::isIntegral << endl;
    cout << "TypeTraits<double>::isFloatingPoint = " << TypeTraits<double>::isFloatingPoint << endl;

    cout << "\n--- Inline Namespace Variables ---" << endl;
    cout << "MAX_CONNECTIONS = " << MAX_CONNECTIONS << endl;
    cout << "APP_NAME = " << APP_NAME << endl;

    cout << "\n--- constexpr Inline Variable ---" << endl;
    cout << "FACTORIAL_5 = " << FACTORIAL_5 << endl;
    static_assert(FACTORIAL_5 == 120, "Factorial of 5 should be 120");

    cout << "\n--- Problem Before C++17 ---" << endl;
    cout << "Before C++17, you had to:" << endl;
    cout << "  1. Declare static members in header" << endl;
    cout << "  2. Define them in a .cpp file" << endl;
    cout << "  3. Risk ODR (One Definition Rule) violations" << endl;

    cout << "\nWith C++17 inline variables:" << endl;
    cout << "  1. Define and declare in header" << endl;
    cout << "  2. No need for .cpp file" << endl;
    cout << "  3. No ODR violations" << endl;

    cout << "\n--- Use Cases ---" << endl;
    cout << "1. Header-only libraries" << endl;
    cout << "2. Global configuration constants" << endl;
    cout << "3. Static class members" << endl;
    cout << "4. Variable templates" << endl;
    cout << "5. Singleton patterns" << endl;

    cout << "\n--- Note ---" << endl;
    cout << "Inline variables must have the same definition in all translation units" << endl;
    cout << "They should usually be const or constexpr" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：在头文件定义 inline constexpr max_connections，并从两个翻译单元引用。
任务 B：定义含 inline static size_t value 的类模板 Counter<T>。
验收条件：多翻译单元链接成功；相同模板实参共享状态，不同实参状态独立。
参考答案：docs/solutions/cpp17.md - 22. inline 变量
*/
