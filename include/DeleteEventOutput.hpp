#pragma once

#include <vector>
#include <iostream>

class DeleteEventOutput {
private:
    // 被取消请求的数量
    // int numAbort_;

    // 被取消请求的 ID 列表
    std::vector<int> abortRequestIDs_;

public:
    // 默认构造函数
    DeleteEventOutput() = default;

    /// @brief 获取被取消请求的数量
    /// @return 被取消请求的数量
    int getNumAbort() const;

    /// @brief 获取被取消请求的 ID 列表
    /// @return 被取消请求的 ID 列表
    const std::vector<int>& getAbortRequestIDs() const;

    /// @brief 添加一个取消请求的 ID
    /// @param reqID 取消请求的 ID
    void addAbortRequestID(int reqID);

    /// @brief 设置被取消请求的 ID 列表
    /// @param abortRequestIDs 被取消请求的 ID 列表（会覆盖当前列表）
    void setAbortRequestIDs(std::vector<int>&& abortRequestIDs);
};

/// @brief 重载流输出运算符
/// @param os 输出流
/// @param DeleteEventOutput 目标对象
/// @return 输出流
std::ostream& operator<<(std::ostream& os, const DeleteEventOutput& deleteEventOutput);
