//
// Created by 81583 on 2026/12/5.
//
#include <iostream>
#include <vector>
using namespace std;


int main() {
    vector<int> occupied{0,0,0};
    int copy = occupied.at(0);
    copy = 1;

    cout << copy;

    //把引用绑定到第一个元素，修改original会修改容器中索引为0的元素
    int& original = occupied.at(0);
    original = 1;

    cout << occupied.at(0) << '\n';
    return 0;
}

