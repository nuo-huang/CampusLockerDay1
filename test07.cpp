#include <iostream>
#include <vector>
using namespace std;
/**
 *数组：数组是定长的 int arr[10] 数组的数据是单一的
 *vector解决什么问题：可以实现动态开缩容
 */

int main() {
    //指定vector中存储的数据类型是整型
    vector<int> v1;
    vector<int> v2 = {1,2,3,4};
    vector<int> v3(5,10);

    //增删元素
    v1.push_back(5);//尾部插入元素
    v1.pop_back();//删除尾部元素

    //访问元素
    cout << v2[0];//下标越界了（不会做越界检查）
    cout << v2.at(0);//越界以后会抛出异常

    //常用操作
    cout << v2.size();//返回元素的个数
    cout << v2.empty();//判断是否为空
    //v2.clear();//清空所有元素

    //遍历
    for (int x : v2) {
        cout << x << " ";
    }

    return 0;
}
