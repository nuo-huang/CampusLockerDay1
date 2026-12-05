#include <iostream>
/*
 * 类的定义：是一类事务的抽象
 * 对象:该类事务中具体存在的每一个个体
 * 构造函数：构造函数就是用来创建创建对象，也可以给属性进行赋值，构造函数是的名称要和类名保持一致,
 *         构造函数在对象创建的时候自动调用
 * 私有属性（private）智能在当前类当中去使用，公共属性(public)。
 * 语法：
 *      class  类名（类名的首字母是大写的）{
 *          属性；
 *          函数
 *      }
 */
class LockerCell {

    //定义私有属性
private:
    //格口的编号在创建的时候就已经确定了
    int id_;
    bool occupied_;

public:
    //通过构造函数给属性赋值
    explicit LockerCell(int id) : id_(id), occupied_(false) {}

    //给函数上添加const就说明返回值是只读属性
    int id() const{ return id_; }

    //用于判断当前格口是否空闲
    bool isFree() const { return !occupied_; }


    //存件之前检查状态和必要的数据，成功后才允许改写格口
    bool stroe() {
        if (occupied_) {
            return false;
        }

        occupied_ = true;
        return true;
    }

};
int main(int argc, char *argv[]) {
    //构建对象
    LockerCell first(1);
    LockerCell second(2);

    std::cout << std::boolalpha;
    std::cout << first.id() << std::endl;
    std::cout << second.id() << std::endl;
    std::cout << first.stroe() << std::endl;
    std::cout << second.stroe() << std::endl;
    return 0;
}

