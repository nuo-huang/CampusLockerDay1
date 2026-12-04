#include <iostream>
#include <string>

// 快递单结构体：单号、收件人、取件码
struct Parcel {
    std::string trackingNumber;
    std::string receiver;
    std::string pickupCode;
};

// 格口状态枚举
enum class CellState {
    Free,
    Occupied,
};

// 操作结果状态枚举
enum class ResultStatus {
    Success,
    FailedFull,
};

// 操作结果结构体
struct OperationResult {
    ResultStatus status;
    int cellId;           // 仅在 Success 时有效，失败时设为 -1
    std::string message;
};

void printParcel(const std::string& label, const Parcel& parcel) {
    std::cout << label << " -> "
              << "Tracking: " << parcel.trackingNumber
              << ", Receiver: " << parcel.receiver
              << ", PickupCode: " << parcel.pickupCode << '\n';
}

void printResult(const std::string& label, const OperationResult& result) {
    std::cout << label << " -> " << result.message;
    // 只有在成功的时候才显示格口编号
    if (result.status == ResultStatus::Success) {
        std::cout << " (Cell ID: " << result.cellId << ")";
    }
    std::cout << '\n';
}

int main() {
    // 1. 定义两份包裹对象并输出各自的单号、收件人和取件码
    const Parcel first{"000123", "zhangsan", "10001"};
    const Parcel second{"SF123", "lisi", "10002"};

    printParcel("Parcel 1", first);
    printParcel("Parcel 2", second);

    // 2. 结合格口状态创建两个操作结果：一个成功，一个满柜失败
    CellState state = CellState::Free;

    OperationResult successResult{};
    if (state == CellState::Free) {
        state = CellState::Occupied;
        successResult = {ResultStatus::Success, 1, "Store success"};
    } else {
        successResult = {ResultStatus::FailedFull, -1, "Store failed: locker is full"};
    }

    OperationResult fullResult{};
    if (state == CellState::Free) {
        state = CellState::Occupied;
        fullResult = {ResultStatus::Success, 2, "Store success"};
    } else {
        fullResult = {ResultStatus::FailedFull, -1, "Store failed: locker is full"};
    }

    // 3. 输出操作结果（仅成功时显示格口编号）
    printResult("Result 1", successResult);
    printResult("Result 2", fullResult);

    return 0;
}