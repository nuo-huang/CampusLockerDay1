//
// Created by 81583 on 2026/12/4.
//
/**
 *函数的职责：一个函数至少要说明三件事情，接收什么输入，完成什么事情，返回什么结果
 */
#include <iostream>
#include <string>

//函数在定义的时候定义的参数叫做形参
//string& 表示可以修改引用，给参数赋值的时候会给改变调用方的原变量
bool canCreateParcel(const std::string& number,
    const std::string& receiver) {
    return !number.empty() && !receiver.empty();
}

//检查单号是否是有效的
bool isValidCellId(int id) {
    return id >= 1 && id <= 12;
}

int main() {
    std::cout << std::boolalpha;
    //调用函数,调用函数的时候直接使用函数名，传入对应的参数。函数调用的时候传递的参数叫做实参，实参值会赋值给形参
    std::cout << canCreateParcel("SF001","zhangsan") << '\n';
    std::cout << isValidCellId(1) << '\n';

    return 0;
}

