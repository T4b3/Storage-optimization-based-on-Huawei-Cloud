#pragma once

#include <vector>
#include <unordered_map>
#include <cmath>
#include <queue>
#include <functional>
#include <set>
#include <iomanip>

#include "GlobalPreprocessInfo.hpp"
#include "Head.hpp"
#include "Disk.hpp"
#include "Object.hpp"
#include "ReplicaInfo.hpp"
#include "ReadRequest.hpp"
#include "ReadRequestList.hpp"
#include "DeleteEventInput.hpp"
#include "DeleteEventOutput.hpp"
#include "WriteEventInput.hpp"
#include "WriteEventOutput.hpp"
#include "ReadEventInput.hpp"
#include "ReadEventOutput.hpp"
#include "GarbageEventOutput.hpp"
#include "CurvesGroup.hpp"
#include "HyperParameters.hpp"

class Server {
private:
    /// @brief 全局预处理阶段提供的信息
    GlobalPreprocessInfo info_;

    /// @brief 硬盘列表
    std::vector<Disk> diskList_;

    /// @brief 对象索引表：对象 ID -> 对象
    std::unordered_map<int, Object> objectMap_;

    /// @brief 副本数量
    // int numReplicas_;

    /// @brief 副本列表索引表：对象 ID -> 副本列表
    std::unordered_map<int, std::vector<ReplicaInfo>> replicaListMap_;

    /// @brief 未完成的读取请求列表
    ReadRequestList pendingRequestList_;

    /// @brief 超时的读取请求列表
    // ReadRequestList timeoutRequestList_;

    /// @brief 服务器时间
    int currentFrame_;

    /// @brief 分数时间系数
    std::vector<double> f;

    /// @brief 分数对象大小系数
    std::vector<double> g;

    /// @brief 繁忙惩罚系数
    std::vector<double> h;

    /// @brief 动作记忆表。prevCostIdx - 一维下标，对应前一次动作消耗。situation - 未来 16 个单元格是否需要读取组成的整数。actMemo_[prevCostIdx][situation] - 应执行动作
    std::vector<std::vector<char>> actMemo_;

    /// @brief 消耗映射表，prevCost -> prevCostIdx
    std::unordered_map<int, int> costToIdxMap_;

    std::vector<std::vector<int>> jumpCnt = std::vector<std::vector<int>>(10, std::vector<int>(2, 0));
    std::vector<std::vector<int>> passCnt = std::vector<std::vector<int>>(10, std::vector<int>(2, 0));
    std::vector<std::vector<int>> readCnt = std::vector<std::vector<int>>(10, std::vector<int>(2, 0));
    double timeoutScore = 0;
    std::vector<std::pair<int, int>> timeoutReqList;
    std::vector<double> diskScores = std::vector<double>(10, 0.0);
    int numCompeleted = 0;

    /// @brief 硬盘响应表
    std::vector<std::set<int>> responseTable_;

    /// @brief 硬盘繁忙标记列表
    std::vector<bool> diskBusyList_;

    /// @brief 垃圾缓存区索引表：对象 ID -> 垃圾缓存区中的一号副本
    std::unordered_map<int, ReplicaInfo> garbageBufferMap_;

    /// @brief 生成所有硬盘的分区表
    /// @return 所有硬盘的分区表
    std::vector<std::vector<Partition>> generatePartitionTable();

    /// @brief 获取硬盘存储单元是否需要读取
    /// @param diskID 硬盘 ID
    /// @param unitID 存储单元 ID
    /// @return true 表示需要读取
    bool isUnitNeedRead(int diskID, int unitID);
    
    /// @brief 计算硬盘的存储单元分数列表
    /// @param diskID 硬盘 ID
    /// @return 硬盘的存储单元分数列表
    std::vector<double> computeDiskScores(int diskID);

    /// @brief 计算分区剩余1/5的存储单元分数列表      jyy
    /// @param diskID 硬盘 ID
    /// @return 剩余区域的分/单元数组
    std::vector<double> computeAreaScores(int diskID, int unitID);

    /// @brief 设置两个磁头的区域划分
    /// @param diskID 硬盘 ID
    /// @param headID 磁头 ID
    void setDiskHeadsArea(int diskID, int headID);

    /// @brief 初始化动作记忆表
    void initializeActMemo();

public:
    /// @brief 默认构造函数
    Server() = default;

    /// @brief 构造一个多硬盘存储阵列服务器
    /// @param info 全局预处理阶段信息（依赖注入，请确保在外部完成初始化）
    Server(GlobalPreprocessInfo&& info);

    /// @brief 每个时间片的服务器初始化
    /// @param currentFrame 当前时间片 
    void frameInitialize(int currentFrame);

    /// @brief 进行对象删除事件
    /// @param deleteInput 对象删除事件交互输入
    /// @return 对象删除事件交互输出
    DeleteEventOutput deleteEvent(DeleteEventInput& deleteInput);

    /// @brief 进行对象写入事件
    /// @param writeInput 对象写入事件交互输入
    /// @return 对象写入事件交互输出
    WriteEventOutput writeEvent(WriteEventInput& writeInput);

    /// @brief 进行对象读取事件
    /// @param readList 对象读取事件交互输入
    /// @return 对象读取事件交互输出
    ReadEventOutput readEvent(ReadEventInput& readInput, int currentFrame);

    /// @brief 进行垃圾回收事件
    /// @return 垃圾回收事件交互输出
    GarbageEventOutput garbageEvent();

};