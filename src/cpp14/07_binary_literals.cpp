/*
理论摘要：
- 0b 二进制字面量直接表达位布局，适合权限、寄存器和协议掩码。
- 数字分隔符 ' 只提高可读性，不改变数值和类型。
- 分隔符可用于多种进制和浮点字面量，但不能替代清晰的单位命名。
- 大整数仍需选择合适后缀，避免类型过窄和算术溢出。
- 常见陷阱：分隔符位置必须合法，且不同分组方式可能误导读者。
详细理论：docs/theory/cpp14.md - 17. 二进制字面量与数字分隔符
*/
#include <iostream>
#include <iomanip>
#include <bitset>

using namespace std;

int main() {
    cout << "=== C++14: Binary Literals and Digit Separators ===" << endl;

    cout << "\n--- Binary Literals (0b prefix) ---" << endl;
    int bin1 = 0b1010;
    int bin2 = 0B11110000;
    cout << "0b1010 = " << bin1 << endl;
    cout << "0B11110000 = " << bin2 << endl;
    cout << "0b1010 in hex: 0x" << hex << bin1 << dec << endl;
    cout << "0b1010 as bits: " << bitset<8>(bin1) << endl;

    cout << "\n--- Digit Separators (') ---" << endl;
    long long bigNum = 1'000'000'000LL;
    cout << "1'000'000'000 = " << bigNum << endl;

    double pi = 3.141'592'653'589'793;
    cout << "3.141'592'653'589'793 = " << pi << endl;

    unsigned int hexNum = 0xDEAD'BEEF;
    cout << "0xDEAD'BEEF = " << hex << hexNum << dec << endl;
    cout << "0xDEAD'BEEF as bits: " << bitset<32>(hexNum) << endl;

    int binWithSep = 0b1010'1010'1010'1010;
    cout << "0b1010'1010'1010'1010 = " << binWithSep << endl;
    cout << "As bits: " << bitset<16>(binWithSep) << endl;

    cout << "\n--- Mixed Examples ---" << endl;
    unsigned int flags = 0b1010'0101;
    cout << "Flags 0b1010'0101 = " << bitset<8>(flags) << endl;

    unsigned int red = 0xFF'00'00;
    unsigned int green = 0x00'FF'00;
    unsigned int blue = 0x00'00'FF;
    cout << "Red: 0x" << hex << red << ", Green: 0x" << green << ", Blue: 0x" << blue << dec << endl;

    cout << "\n--- Large Numbers ---" << endl;
    long long nationalDebt = 28'000'000'000'000LL;
    cout << "National debt approx: $" << nationalDebt << endl;

    long long lightSpeed = 299'792'458LL;
    cout << "Speed of light: " << lightSpeed << " m/s" << endl;

    double avogadro = 6.022'140'76e23;
    cout << "Avogadro's number: " << avogadro << endl;

    cout << "\n--- Binary Manipulation ---" << endl;
    int byte1 = 0b1101'0110;
    int byte2 = 0b1010'1101;
    cout << "byte1: " << bitset<8>(byte1) << endl;
    cout << "byte2: " << bitset<8>(byte2) << endl;
    cout << "AND:   " << bitset<8>(byte1 & byte2) << endl;
    cout << "OR:    " << bitset<8>(byte1 | byte2) << endl;
    cout << "XOR:   " << bitset<8>(byte1 ^ byte2) << endl;
    cout << "NOT 1: " << bitset<8>(~byte1) << endl;

    cout << "\n--- Compatibility Note ---" << endl;
    cout << "Digit separators can be placed anywhere except:" << endl;
    cout << "  - At the beginning" << endl;
    cout << "  - At the end" << endl;
    cout << "  - Next to a decimal point" << endl;
    cout << "  - Next to a prefix like 0x or 0b" << endl;

    cout << "\nValid examples:" << endl;
    cout << "  1'000'000" << endl;
    cout << "  0xDEAD'BEEF" << endl;
    cout << "  0b1010'1010" << endl;
    cout << "  3.141'592" << endl;

    cout << "\nInvalid examples (would not compile):" << endl;
    cout << "  '1000000" << endl;
    cout << "  1000000'" << endl;
    cout << "  0x'DEADBEEF" << endl;
    cout << "  3'.141592" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：用二进制字面量定义读、写、执行权限位，并组合检查权限。
任务 B：用数字分隔符表达 1 MiB、2.4 GHz 和一个 16 位掩码。
验收条件：权限检查使用按位运算，加入或去掉分隔符不改变数值。
参考答案：docs/solutions/cpp14.md - 17. 二进制字面量与分隔符
*/
