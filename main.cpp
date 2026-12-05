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
#include <vector>

//使用枚举表示格口的一个占用状态
enum class CellSate {Free,Occupied};
enum class ResultCode {
    Success,//成功
    InvalidInput,//满柜
    DuplicateTrackingNumber,//重复单号
    Full,
    PickupCoedNotFound,//找不到取件码
    CodeRangeExhausted

};

//包裹信息结构体
struct Parcel {
    std::string trackingNumber;
    std::string receiver;
    std::string pickupCode;
};

//把处理结果类型，格口编号，取件码一起返回
struct OperationResult {
    ResultCode code;
    //成功时编号。失败的时候约定用-1
    int cellId;
    //取件码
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
    bool hasTrackingNumber(const std::string& number) const{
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

//负责跨格口的业务处理，查重，分配，取件和统计
class LockerService {
private:
    //容器中每个元素都是一个独立的格口，保存各自的编号，状态，包裹
    std::vector<LockerCell> cells_;
    //保持投递成功的取件码
    int nextCode_;
    bool hasTrackingNumber(const std::string& number) const {
        for (const LockerCell& cell : cells_) {
            if (cell.hasTrackingNumber(number)) {
                return true;
            }
        }
        return false;
    }
public:
    LockerService() : cells_{} {
        for (int id = 1; id <= 12; ++id) {
            //在容器的末尾使用id构造一个格口对象
            cells_.emplace_back(id);
        }

    }
    //投递的时候依次检查，输入，重复，找空的格口，最后写入包裹
    OperationResult deliver(const std::string& number,
        const std::string& receiver) {
        if (number.empty() || receiver.empty()) {
            return {ResultCode::InvalidInput,-1,""};
        }

        //如果已经有相同单号的时候返回，避免重复投递
        if (hasTrackingNumber(number)) {
            return {ResultCode::DuplicateTrackingNumber,-1,""};
        }

        for ( LockerCell& cell : cells_) {
            if (cell.isFree()) {
                //生成取件码
                if (nextCode_ > 999999) {
                    return {ResultCode::CodeRangeExhausted,-1,""};
                }

                std::string code = std::to_string(nextCode_);
                //封装包裹信息
                Parcel parcel{number,receiver,code};

                if (!cell.store(parcel)) {
                    return {ResultCode::InvalidInput,-1,""};
                }
                ++nextCode_;
                return {ResultCode::Success,cell.id(),code};
            }
        }

        return {ResultCode::Full,-1,""};
    }

    /**
     *
     * @param code  取件码
     * @return
     */
    OperationResult  pickup(const std::string& code) {
        if (code.empty()) {
            return {ResultCode::InvalidInput,-1,""};
        }

        for (LockerCell& cell : cells_) {
            if (cell.matchsPickupCode(code)) {
                int id = cell.id();
                //取件完成以后格口是需要被释放的
                cell.take();
                return{ResultCode::Success,id,""};
            }
        }

        return {ResultCode::PickupCoedNotFound,-1,""};
    }

    //统计空余格口的数量
    int freeCount() const {
        int count  = 0;
        //使用只读引用在遍历
        for (const LockerCell& cell : cells_) {
            if (cell.isFree()) {
                ++count;
            }
        }

        return count;
    }

    //统计格口的总数
    int capacity() const {
        //将返回的数据转换为整型
        return static_cast<int>(cells_.size());
    }

    //快照
    std::vector<LockerCell> snapshot() const {
        return cells_;
    }
};
std::string resultMessage(ResultCode code) {
    switch (code) {
        case ResultCode::Success:return "Success";
        case ResultCode::InvalidInput:return "input must not be empty";
        case ResultCode::DuplicateTrackingNumber:
            return "duplicate tracking number";
        case ResultCode::Full:return "full";
        case ResultCode::PickupCoedNotFound:
            return "Pickup coed not found";
        case ResultCode::CodeRangeExhausted:
            return "Code range exhausted";
    }

    return "unknown error";
}
void printStatus(const LockerService& service) {
    std::cout << "Free: " << service.freeCount() <<
        "/" << service.capacity() << '\n';

    for (const LockerCell& cell : service.snapshot()) {
        std::cout << "Cell " << cell.id() << ": "
        << (cell.isFree() ? "Free":"Occupied" );

        //只有在占用的情况下才显示包裹单号
        if (!cell.isFree()) {
            std::cout << ", tracking = " << cell.trackingNumber();
        }

        std::cout << '\n';
    }
}
int main() {
    //创建一次服务
    LockerService service;
    std::string command;
    while (true) {
        std::cout << "1,Deliver 2 Pickup 3 Status 0 Exit \n";

        if (!std::getline(std::cin, command)) {

            break;
        }
        //存件
        if (command == "1") {
            std::string number;
            std::string receiver;
            std::cout << "Tracking number:";
            if (!std::getline(std::cin, number)) {
                break;
            }

            std::cout << "Receiver:";
            if (!std::getline(std::cin, receiver)) {
                break;
            }

            const OperationResult result = service.deliver(number,receiver);
            std::cout << resultMessage(result.code) << '\n';

            //只有存 成功了才能读取到有效的编号
            if (result.code == ResultCode::Success) {
                std::cout << "Cell=" << result.cellId
                          << ",code=" << result.pickupCode << '\n';
            }
        }else if (command == "2") {
            std::string code;
            std::cout << "Pickup code:";
            if (!std::getline(std::cin, code)) {
                break;
            }
            const OperationResult result = service.pickup(code);
            std::cout << resultMessage(result.code) << '\n';
            if (result.code == ResultCode::Success) {
                std::cout << "Released cell=" << result.cellId << '\n';
            }
        }else if (command == "3") {
            printStatus(service);
        }else {
            std::cout << "Unknown command\n";
        }
    }
    return 0;
}

