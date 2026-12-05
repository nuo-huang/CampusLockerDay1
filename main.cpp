// #include <iostream>
// //用字符串的方式保存单号，姓名，取件码
// #include <string>
//
// int main() {
//     //我们快递柜的格口是固定，所以我们使用const进行修饰，后续只能读不能改
//     const int total = 12;
//     //初始化的时候有三个格口被占用
//     int occupied = 3;
//
//     //用于保持
//     const std::string tracking = "000123";
//     std::cout << "Before :" << total - occupied << '\n';
//
//     occupied = occupied + 1;
//     std::cout << "After :" << total - occupied << '\n';
//
//     return 0;
//
// }

#include <iostream>
#include <string>

//使用枚举表示格口的一个占用状态
enum class CellSate {Free,Occupied};

//包裹信息结构体
struct Parcel {
    std::string trackingNumber;
    std::string receiver;
    std::string pickupCode;
};

class LockerCell {
private:
    int id_;
    //记录当前格口是否被占用的
    CellSate state_;
    //包裹信息
    Parcel parcel_;

public:
    //通过构造函数在初始化的时候将编号进行赋值，并将初始化的状态改为空闲
    explicit LockerCell(int id) : id_(id), state_(CellSate::Free), parcel_{} {}

    //返回当前格口编号
    int id() const { return id_; }
    //判断当前对象的状态呢是否是空闲的
    bool isFree() const { return state_ == CellSate::Free; }
    //查找是否有相同单号在柜内
    bool isTrackingNumber(const std::string& number) {
        //检查一下格口是否有包裹
        return !isFree() && parcel_.trackingNumber == number;
    }

    //取件是要检查取件码信息是否相同，格口状态是否为占用
    bool matchsPickupCode(const std::string& code) {
        return !isFree() && parcel_.pickupCode == code;
    }

    std::string trackingNumber() const {
        return isFree() ? "" : parcel_.trackingNumber;
    }

    //存件的是时候去检查相关的的信息
    bool store(const Parcel& parcel) {
        if (!isFree() || parcel.trackingNumber.empty()
            || parcel.receiver.empty() || parcel.pickupCode.empty()) {
            return false;
        }
        //存件完成
        parcel_ = parcel;
        //将格口的状态标记为占用
        state_ = CellSate::Occupied;
        return true;
    }
    //释放当前格口
    bool take() {
        if (isFree()) {
            return false;
        }

        parcel_ = Parcel{};
        state_ = CellSate::Free;
        return true;
    }
};


int main() {
    LockerCell cell(1);
    const Parcel first{"sf1001","小米","1001"};
    const Parcel second{"1002","张三","10002"};

    std::cout << cell.isFree() << '\n';
    std::cout << cell.store(first) << '\n';
    std::cout << cell.store(second) << '\n';
    return 0;
}

