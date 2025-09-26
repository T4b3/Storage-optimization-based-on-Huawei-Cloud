#pragma once





// #include <string>
// #include <deque>
// #include <cmath>
// #include <algorithm>


#include <vector>
#include <unordered_map>
#include <iostream>

#include "StorageUnit.hpp"
#include "Head.hpp"
#include "Partition.hpp"
#include "Object.hpp"

/// @brief 硬盘类
class Disk {
private:
    /// @brief 硬盘 ID
    int id_;

    /// @brief 有序空间大小
    int orderedSize_;

    /// @brief 存储单元列表
    std::vector<StorageUnit> storageUnitList_;

    /// @brief 磁头列表
    std::vector<Head> headList_;

    /// @brief 分区列表
    std::vector<Partition> partitionList_;

    /// @brief 分区列表索引表：标签 -> 对应分区列表的下标
    std::unordered_map<int, int> tagPartitionMap_;

public:
    /// @brief 默认构造函数
    Disk() = default;

    /// @brief 构造一个硬盘
    /// @param diskID 硬盘 ID
    /// @param diskSize 硬盘大小
    /// @param headList 磁头列表（依赖注入，请确保在外部完成初始化）
    /// @param partitionList 分区列表（依赖注入，请确保在外部完成初始化）
    Disk(int diskID, int diskSize, std::vector<Head>&& headList, std::vector<Partition>&& partitionList);

    /// @brief 获取硬盘 ID
    /// @return 硬盘 ID
    int getID() const;

    /// @brief 获取存储单元列表
    /// @return 存储单元列表
    const std::vector<StorageUnit>& getUnitList() const;

    /// @brief 获取存储单元列表
    /// @return 存储单元列表
    std::vector<StorageUnit>& getUnitList();

    /// @brief 获取磁头列表
    /// @return 磁头列表
    const std::vector<Head>& getHeadList() const;

    /// @brief 获取磁头列表
    /// @return 磁头列表
    std::vector<Head>& getHeadList();

    /// @brief 获取磁头
    /// @param headID 磁头
    /// @return 磁头
    const Head& getHead(int headID) const;

    /// @brief 获取磁头
    /// @param headID 磁头
    /// @return 磁头
    Head& getHead(int headID);

    /// @brief 获取分区列表
    /// @return 分区列表
    const std::vector<Partition> getPartitionList() const;

    /// @brief 获取分区列表
    /// @return 分区列表
    std::vector<Partition> getPartitionList();

    /// @brief 释放指定存储单元
    /// @param unitID 存储单元 ID
    void freeUnit(int unitID);

    /// @brief 获取指定标签分区的剩余容量
    /// @param tag 
    /// @return 指定标签分区的剩余容量
    int getTagPartitionFreeUnits(int tag);

    /// @brief 尝试连续写入对象到有序区
    /// @param object 对象
    /// @return 写入的存储单元列表
    std::vector<int> continuousWrite(const Object& object);

    /// @brief 尝试离散写入对象到有序区
    /// @param object 对象
    /// @return 写入的存储单元列表
    std::vector<int> discreteWrite(const Object& object);

    /// @brief 尝试离散写入对象到垃圾缓存区
    /// @param Object 对象
    /// @return 写入的存储单元列表
    std::vector<int> discreteWriteInGarbageBuffer(const Object& object);

    /// @brief 尝试离散写入对象到无序区
    /// @param object 对象
    /// @return 写入的存储单元列表
    std::vector<int> discreteWriteUnorder(const Object& object);

    /// @brief 获取有序区大小
    /// @return 有序区大小
    int getOrderedSize() const;

    /// @brief 获取指定存储单元
    /// @param unitID 存储单元 ID
    /// @return 指定存储单元
    const StorageUnit& getUnit(int unitID) const;

    /// @brief 获取指定存储单元
    /// @param unitID 存储单元 ID
    /// @return 指定存储单元
    StorageUnit& getUnit(int unitID);

    /// @brief 
    /// @param tag 
    /// @param size 
    void plusFreeUnits(int tag, int size);

    /// @brief 获取指定标签的分区段
    /// @param tag 标签
    /// @return 分区段
    const Partition& getTagPartition(int tag);
};