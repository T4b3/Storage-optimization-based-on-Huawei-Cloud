#pragma once


#include <vector>
#include <iostream>

class GarbageEventOutput {
private:
    /// @brief 交换表，一维是硬盘 ID，二维是交换列表
    std::vector<std::vector<std::pair<int, int>>> swapTable_;

public:
    /// @brief 默认构造函数
    GarbageEventOutput() = default;

    /// @brief 获取交换表
    /// @return 交换表
    const std::vector<std::vector<std::pair<int, int>>>& getSwapTable() const;

    /// @brief 设置交换表
    /// @param swapTable 交换表（移动语义，请确保在外部被正确初始化）
    void setSwapTable(std::vector<std::vector<std::pair<int, int>>>&& swapTable);

};

/// @brief 重载流输出运算符
/// @param os 输出流
/// @param garbageEventOutput 目标对象
/// @return 输出流
std::ostream& operator<<(std::ostream& os, const GarbageEventOutput& garbageEventOutput);