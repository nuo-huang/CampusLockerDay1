#include <iostream>
#include <string>
int main()
{
    //我们快递柜的格口是固定，因此我们是哟个const进行修饰，后续只读不做修改
    const int total = 12;
    //初始化时有三个格口被占用
    int occupied = 3;
    //用于字符串方式保存单号，姓名，取件码
    const std::string tracking = "000123";
    std::cout << "Before :"<< total - occupied << '\n';

    occupied = occupied + 1;
    std::cout << "After :"<< total - occupied << '\n';
    return 0;
}