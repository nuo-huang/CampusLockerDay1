#include <iostream>
#include <string>

int main() {
    bool occupied = false;
    std::string command;


    //反复去显示菜单，遇到推出的命令或者输入流结束以后退出循环
    while (true) {
        std::cout << "1 Store / 2 Take / 3 Status / 0 Exit\n";
        //获取控制台输入的内容
        if (!std::getline(std::cin, command)) {
            break;
        }

        //进入到存件的流程
        if (command == "1") {
            if (occupied) {
                std::cout << "Rejected: already occupied\n";
            }else {
                occupied = true;
                std::cout << "Stored\n";
            }
        }else if (command == "2") {//取件流程
            if (!occupied) {
                std::cout << "Rejected: already free\n";
            }else {
                //取件完成释放格口
                occupied = false;
                std::cout << "Taken\n";
            }
        }else if (command == "3") {
            std::cout << (occupied ? "Occupied" : "Free") << '\n';
        }else {
            std::cout << "Unknown command" << '\n';
        }
        return 0;
    }
}
