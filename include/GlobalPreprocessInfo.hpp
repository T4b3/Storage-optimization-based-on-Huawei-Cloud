#pragma once

#include <vector>
#include <iostream>
#include <string>
#include <sstream>

class GlobalPreprocessInfo {
private:
    
    int numFrames_;             // T，仿真程序共有 T + 105 个时间片，T \in [1, 86400]
    int numTags_;               // M，标签数量，M \in [1, 16]
    int numDisks_;              // N，硬盘数量，N \in [3, 10]
    int numUnitsPerDisk_;       // V，每个硬盘的存储单元数量，V \in [1, 16384]
    int tokenLimitPerHead_;     // G，每个磁头每个时间片内的令牌限制，G \in [64, 1000]
    int maxSwaps_;              // K，每次垃圾回收事件每个硬盘最多的交换存储单元的操作次数，K \in [0, 100]
    int segmentSize_;           // 时间段大小
    int numSegments_;           // 时间段数量
    std::vector<std::vector<int>> numDelete_;  // 标签为 tag 且位于时间段 segment 内的所有 删除 对象大小之和
    std::vector<std::vector<int>> numWrite_;   // 标签为 tag 且位于时间段 segment 内的所有 写入 对象大小之和
    std::vector<std::vector<int>> numRead_;    // 标签为 tag 且位于时间段 segment 内的所有 读取 对象大小之和
    std::vector<int> numReadSum_;
    std::vector<std::vector<double>> numReadRatio_;

    /// @brief 计算读取占比
    void computeRatio();

public:
    /// @brief 默认构造函数
    GlobalPreprocessInfo();

    /// @brief 构造一个全局预处理信息实例
    /// @param numFrames 时间片数量
    /// @param numTags 标签数量
    /// @param numDisks 硬盘数量
    /// @param numUnitsPerDisk 每个硬盘的存储单元数量
    /// @param tokenLimitPerHead 每个磁头在每个时间片内的令牌限制
    GlobalPreprocessInfo(int numFrames, int numTags, int numDisks, int numUnitsPerDisk, int tokenLimitPerHead, int maxSwaps, int segmentSize = 1800);

    /// @brief 获取时间片数量
    /// @return 时间片数量
    int getNumFrames() const;

    /// @brief 设置时间片数量
    /// @param numFrames 时间片数量
    void setNumFrames(int numFrames);

    /// @brief 获取标签数量
    /// @return 标签数量
    int getNumTags() const;

    /// @brief 设置标签数量
    /// @param numTags 标签数量
    void setNumTags(int numTags);

    /// @brief 获取硬盘数量
    /// @return 硬盘数量
    int getNumDisks() const;

    /// @brief 设置硬盘数量
    /// @param numDisks 硬盘数量
    void setNumDisks(int numDisks);

    /// @brief 获取硬盘的存储单元数量
    /// @return 硬盘的存储单元数量
    int getNumUnitsPerDisk() const;

    /// @brief 设置硬盘的存储单元数量
    /// @param numUnitsPerDisk 硬盘的存储单元数量
    void setNumUnitsPerDisk(int numUnitsPerDisk);

    /// @brief 获取磁头每时间片令牌限制
    /// @return 磁头每时间片令牌限制
    int getTokenLimitPerHead() const;

    /// @brief 设置磁头每时间片令牌限制
    /// @param tokenLimitPerHead 磁头每时间片令牌限制
    void setTokenLimitPerHead(int tokenLimitPerHead);

    /// @brief 获取时段末存储单元最大交换次数
    /// @return 时段末存储单元最大交换次数
    int getMaxSwaps() const;

    /// @brief 设置时段末存储单元最大交换次数
    /// @param maxSwaps 时段末存储单元最大交换次数
    void setMaxSwaps(int maxSwaps);

    /// @brief 获取时间段大小
    /// @return 时间段大小
    int getSegmentSize() const;

    /// @brief 设置时间段大小，同步设置时间段数量
    /// @param segmentSize 时间段大小
    void setSegmentSize(int segmentSize);

    /// @brief 获取时间段数量
    /// @return 时间段数量
    int getNumSegments() const;

    /// @brief 获取标签在时段内删除对象大小之和（const 版本）
    /// @return 标签在时段内删除对象大小之和（const 版本）
    const std::vector<std::vector<int>>& getNumDelete() const;

    /// @brief 获取标签在时段内删除对象大小之和（非 const 版本）
    /// @return 标签在时段内删除对象大小之和（非 const 版本）
    std::vector<std::vector<int>>& getNumDelete();

    /// @brief 设置标签在时段内删除对象大小之和（左值引用版本）
    /// @param numDelete 标签在时段内删除对象大小之和（左值引用版本）
    void setNumDelete(const std::vector<std::vector<int>>& numDelete);

    /// @brief 设置标签在时段内删除对象大小之和（右值引用版本）
    /// @param numDelete 标签在时段内删除对象大小之和（右值引用版本）
    void setNumDelete(std::vector<std::vector<int>>&& numDelete);

    /// @brief 获取标签在时段内写入对象大小之和（const 版本）
    /// @return 标签在时段内写入对象大小之和（const 版本）
    const std::vector<std::vector<int>>& getNumWrite() const;

    /// @brief 获取标签在时段内写入对象大小之和（非 const 版本）
    /// @return 标签在时段内写入对象大小之和（非 const 版本）
    std::vector<std::vector<int>>& getNumWrite();

    /// @brief 设置标签在时段内写入对象大小之和（左值引用版本）
    /// @param numWrite 标签在时段内写入对象大小之和（左值引用版本）
    void setNumWrite(const std::vector<std::vector<int>>& numWrite);

    /// @brief 设置标签在时段内写入对象大小之和（右值引用版本）
    /// @param numWrite 标签在时段内写入对象大小之和（右值引用版本）
    void setNumWrite(std::vector<std::vector<int>>&& numWrite);

    /// @brief 获取标签在时段内读取对象大小之和（const 版本）
    /// @return 标签在时段内读取对象大小之和（const 版本）
    const std::vector<std::vector<int>>& getNumRead() const;

    /// @brief 获取标签在时段内读取对象大小之和（非 const 版本）
    /// @return 标签在时段内读取对象大小之和（非 const 版本）
    std::vector<std::vector<int>>& getNumRead();

    /// @brief 设置标签在时段内读取对象大小之和（左值引用版本）
    /// @param numRead 标签在时段内读取对象大小之和（左值引用版本）
    void setNumRead(const std::vector<std::vector<int>>& numRead);

    /// @brief 设置标签在时段内读取对象大小之和（右值引用版本）
    /// @param numRead 标签在时段内读取对象大小之和（右值引用版本）
    void setNumRead(std::vector<std::vector<int>>&& numRead);

    /// @brief 转换为字符串表示（用于调试）
    /// @return 字符串表示
    std::string toString() const;

    /// @brief 获得读取占比
    /// @param tag 标签
    /// @param seg 时段
    /// @return 读取占比
    double getReadRatio_TagSeg(int tag, int seg);

    /// @brief 获取时段读取请求总量
    /// @param seg 时段
    /// @return 读取请求总量
    int getNumReadSum(int seg);

    /// @brief 获取读取占比表
    /// @return 读取占比表
    std::vector<std::vector<double>> getReadRatio();
};

/// @brief 重载流提取运算符
/// @param is 输入流
/// @param info 目标对象
/// @return 输入流
std::istream& operator>>(std::istream& is, GlobalPreprocessInfo& info);