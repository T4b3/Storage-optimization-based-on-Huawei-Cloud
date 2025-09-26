#pragma once

/// @brief 硬盘的分区类
class Partition {
private:
    /// @brief 分区起始存储单元 ID
    int startUnitID_;

    /// @brief 分区大小
    int size_;

    /// @brief 分区剩余存储单元数量
    int freeUnits_;

    /// @brief 分区标签
    int tag_;

public:
    /// @brief 默认构造函数
    Partition() = default;

    /// @brief 构造一个硬盘分区
    /// @param startUnitID 起始存储单元 ID
    /// @param size 大小
    Partition(int startUnitID, int size, int tag);

    /// @brief 获取分区起始存储单元 ID
    /// @return 分区起始存储单元 ID
    int getStart() const;

    /// @brief 获取分区终止存储单元 ID
    /// @return 分区终止存储单元 ID
    int getEnd() const;

    /// @brief 获取分区大小
    /// @return 分区大小
    int getSize() const;

    /// @brief 获取分区可用存储单元数量
    /// @return 分区可用存储单元数量
    int getFreeUnits() const;

    /// @brief 获取分区标签
    /// @return 分区标签
    int getTag() const;

    /// @brief 减去分区可用存储单元数量
    /// @param value 减数
    void minusFreeUnits(int value);

    /// @brief 加上分区可用存储单元数量
    /// @param value 加数
    void plusFreeUnits(int value);
};