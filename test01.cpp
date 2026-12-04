#include <iostream>
#include <string>

int main() {
    const int totalCells = 12;
    int occupiedCells = 3 ;

    //声明单号可以包含字母，数字
    std::string trackingNumber;
    //收件人信息
    std::string receiver;

    std::cout << "Tracking number:";
    //将整行的数据写入到一个变量
    //getline 可以将一行数据写入到变量中
    if (!std::getline(std::cin, trackingNumber)) {
        return 1;
    }

    std::cout << "Receiver:";
    if (!std::getline(std::cin, receiver)) {
        return 1;
    }

    if (trackingNumber.empty() || receiver.empty()) {
        std::cout << " 单号或者收件人信息不能为空 \n" ;
        return 1;
    }

    std::cout << "Tracking = " << trackingNumber << '\n';
    std::cout << "Receiver = " << receiver << '\n';
    std::cout << "Free = " << totalCells - occupiedCells << '\n';


    return 0;
}
