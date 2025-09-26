#pragma once

#include <vector>
#include <iostream>

class DeleteEventInput {
private:
    // 删除对象的数量
    int numDelete_;

    // 删除对象的 ID 列表
    std::vector<int> deleteObjectIDs_;

public:
    /// @brief 默认构造函数
    DeleteEventInput() = default;

    /// @brief 构造一个删除事件输入
    /// @param numDelete 删除对象的数量
    /// @param deleteObjectIDs 删除对象的 ID 列表
    DeleteEventInput(int numDelete, std::vector<int>& deleteObjectIDs);
    
    /// @brief 获取删除对象的数量
    /// @return 删除对象的数量
    int getNumDelete() const;

    /// @brief 获取删除对象的 ID 列表
    /// @return 删除对象的 ID 列表
    const std::vector<int>& getDeleteObjectIDs() const;
};

/// @brief 重载流提取运算符
/// @param is 输入流
/// @param deleteEventInput 目标对象
/// @return 输入流
std::istream& operator>>(std::istream& is, DeleteEventInput& deleteEventInput);