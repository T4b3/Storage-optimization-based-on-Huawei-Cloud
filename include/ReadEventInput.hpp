#pragma once

#include <vector>
#include <iostream>

class ReadEventInput {
private:
    /// @brief 读取请求数量
    int numRead_;

    /// @brief 读取请求列表：first - 请求 ID，second - 对象 ID
    std::vector<std::pair<int, int>> readRequestList_;

public:
    /// @brief 默认构造函数
    ReadEventInput() = default;

    /// @brief 构造一个读取事件输入
    /// @param numRead 读取请求数量
    /// @param readRequestList 读取请求列表
    ReadEventInput(int numRead, std::vector<std::pair<int, int>>& readRequestList);

    /// @brief 获取读取请求数量
    /// @return 读取请求数量
    int getNumRead() const;

    /// @brief 获取读取请求列表
    /// @return 读取请求列表
    const std::vector<std::pair<int, int>>& getReadRequestList() const;
};

/// @brief 重载流提取运算符
/// @param is 输入流
/// @param readEventInput 目标对象
/// @return 输入流
std::istream& operator>>(std::istream& is, ReadEventInput& readEventInput);