#pragma once

#include <vector>
#include <string>

#include <iostream>

class ReadEventOutput {
private:
    /// @brief 磁头动作表
    std::vector<std::vector<std::string>> actionTable_;

    /// @brief 完成的请求列表
    std::vector<int> completedRequestList_;

    /// @brief 繁忙的请求列表
    std::vector<int> busyRequestList_;

public:
    /// @brief 默认构造函数
    ReadEventOutput() = default;

    /// @brief 获取磁头动作表
    /// @return 磁头动作表
    const std::vector<std::vector<std::string>>& getActionTable() const;

    /// @brief 设置磁头动作表
    /// @param actionTable 磁头动作表（移动语义，请确保在外部被正确初始化）
    void setActionTable(std::vector<std::vector<std::string>>&& actionTable);

    /// @brief 获取完成请求列表
    /// @return 完成请求列表
    const std::vector<int>& getCompletedRequestList() const;

    /// @brief 添加一个完成请求
    /// @param reqID 请求 ID
    void addCompletedRequest(int reqID);

    /// @brief 获取繁忙请求列表
    /// @return 繁忙请求列表
    const std::vector<int>& getBusyRequestList() const;

    /// @brief 添加一个繁忙请求
    /// @param reqID 请求 ID
    void addBusyRequest(int reqID);

    /// @brief 设置完成的请求列表
    /// @param completedRequestList 完成的请求列表（移动语义，请确保在外部被正确定义）
    void setCompletedRequest(std::vector<int>&& completedRequestList);

    /// @brief 设置繁忙的请求列表
    /// @param busyRequestList 繁忙的请求列表（移动语义，请确保在外部被正确定义）
    void setBusyRedquest(std::vector<int>&& busyRequestList);

};

/// @brief 重载流输出运算符
/// @param os 输出流
/// @param readEventOutput 目标对象
/// @return 输出流
std::ostream& operator<<(std::ostream& os, const ReadEventOutput& readEventOutput);