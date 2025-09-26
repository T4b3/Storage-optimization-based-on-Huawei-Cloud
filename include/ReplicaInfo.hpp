#pragma once

#include <vector>

class ReplicaInfo {
private:
    int disk_;                 // 硬盘位置
    std::vector<int> units_;   // 存储单元列表
    bool inGarbageBuffer_;

public:
    /// @brief 默认构造函数
    ReplicaInfo() : disk_(0), units_(), inGarbageBuffer_(false) {}

    /// @brief 构造函数
    /// @param disk 硬盘位置
    /// @param units 存储单元列表（左值引用）
    ReplicaInfo(int disk, const std::vector<int>& units, bool inGarbageBuffer_ = false);

    /// @brief 构造函数（支持右值引用）
    /// @param disk 硬盘位置
    /// @param units 存储单元列表（右值引用）
    ReplicaInfo(int disk, std::vector<int>&& units, bool inGarbageBuffer_ = false);

    /// @brief 获取副本所在硬盘位置
    /// @return 副本所在硬盘位置
    int getDisk() const;

    /// @brief 获取副本是否位于垃圾缓存区的标识
    /// @return 副本是否位于垃圾缓存区的标识
    bool getInGarbageBuffer() const;

    /// @brief 设置副本所在硬盘位置
    /// @param disk 副本所在硬盘位置
    void setDisk(int disk);

    /// @brief 获取副本的存储单元列表
    /// @return 副本的存储单元列表
    const std::vector<int>& getUnits() const;

    /// @brief 设置副本的存储单元列表（左值引用）
    /// @param units 副本的存储单元列表（左值引用）
    void setUnits(const std::vector<int>& units);

    /// @brief 设置副本的存储单元列表（右值引用）
    /// @param units 副本的存储单元列表（右值引用）
    void setUnits(std::vector<int>&& units);

    /// @brief 设置副本是否位于垃圾缓存区的标识
    /// @param flag true 表示位于垃圾缓存区
    void setInGarbageBuffer(bool flag);
};