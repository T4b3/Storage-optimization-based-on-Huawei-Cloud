#pragma once

#include <vector>
#include <iostream>

#include "ReplicaInfo.hpp"

class WriteEventOutput {
private:
    // 写入对象的数量
    // int numWrite_;

    // 写入对象的 ID 列表
    std::vector<int> objectIDs_;

    // 写入信息
    // writeInfos_[i][j] 表示第 i 个对象的第 j 个副本的写入信息
    std::vector<std::vector<ReplicaInfo>> writeInfos_;

public:
    /// @brief 默认构造函数
    WriteEventOutput() = default;

    /// @brief 获取写入对象的 ID 列表
    /// @return 写入对象的 ID 列表
    const std::vector<int>& getObjectIDs() const;

    /// @brief 获取写入信息
    /// @return 写入信息
    const std::vector<std::vector<ReplicaInfo>>& getWriteInfos() const;

    /// @brief 添加一个写入对象的 ID
    /// @param objID 写入对象的 ID
    void addObjectID(int objID);

    /// @brief 添加一个写入副本信息
    /// @param repInfo 写入副本信息
    void addReplicaInfo(ReplicaInfo& repInfo);
};

/// @brief 重载流输出运算符
/// @param os 输出流
/// @param writeEventOutput 目标对象
/// @return 输出流
std::ostream& operator<<(std::ostream& os, const WriteEventOutput& writeEventOutput);
