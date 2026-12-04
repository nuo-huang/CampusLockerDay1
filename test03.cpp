#include <iostream>
#include <string>

int main() {
    bool occupied = false;
    std::string command;

    // 反复显示菜单，遇到退出命令或输入流结束以后退出循环
    while (true) {
        std::cout << "1 Store / 2 Take / 3 Status / 0 Exit\n";
        if (!std::getline(std::cin, command)) {
            break;
        }

        if (command == "0") {
            std::cout << "Bye\n";
            break;
        } else if (command == "1") {
            if (occupied) {
                std::cout << "Rejected: already occupied\n";
            } else {
                occupied = true;
                std::cout << "Stored\n";
            }
        } else if (command == "2") {
            if (!occupied) {
                std::cout << "Rejected: already free\n";
            } else {
                occupied = false;
                std::cout << "Taken\n";
            }
        } else if (command == "3") {
            std::cout << (occupied ? "Occupied" : "Free") << '\n';
        } else {
            std::cout << "Unknown command\n";
        }
    }

    return 0;
}