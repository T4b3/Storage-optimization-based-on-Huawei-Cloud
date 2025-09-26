#pragma once

#include <vector>
#include <iostream>

#include "Object.hpp"

class WriteEventInput {
private:
    // 写入对象的数量
    int numWrite_;

    // 写入对象的信息列表
    std::vector<Object> writeObjectInfos_;

public:
    /// @brief 默认构造函数
    WriteEventInput() = default;

    /// @brief 构造一个写入事件输入
    /// @param numWrite 写入对象的数量
    /// @param writeObjectInfos 写入对象的信息列表
    WriteEventInput(int numWrite, std::vector<Object>& writeObjectInfos);

    /// @brief 获取写入对象的数量
    /// @return 写入对象的数量
    int getNumWrite() const;

    /// @brief 获取写入对象的信息列表
    /// @return 写入对象的信息列表
    const std::vector<Object>& getWriteObjectInfos() const;
};

/// @brief 重载流提取运算符
/// @param is 输入流
/// @param writeEventInput 目标对象
/// @return 输入流
std::istream& operator>>(std::istream& is, WriteEventInput& writeEventInput);