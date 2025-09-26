#pragma once

#include <queue>
#include <cmath>

/// @brief 磁头动作枚举类
enum class HeadActions {
    JUMP,
    PASS,
    READ
};

/// @brief 磁头类
class Head {
private:
    /// @brief 磁头所在硬盘 ID
    int diskID_;

    /// @brief 磁头所在存储单元 ID
    int unitID_;

    /// @brief 磁头执行 JUMP 操作消耗的令牌数
    int jumpCost_;

    /// @brief 硬盘大小，即存储单元数量
    int diskSize_;

    /// @brief 历史记录上限
    int historyLimit_;

    /// @brief 扫描起始存储单元 ID
    int scanStartUnitID_;

    /// @brief 扫描终止存储单元 ID
    int scanEndUnitID_;

    /// @brief 磁头动作历史记录
    std::deque<HeadActions> actionHistory_;

    /// @brief 磁头令牌消耗历史记录
    std::deque<int> tokenCostHistory_;

    /// @brief 磁头位置历史记录
    std::deque<int> unitIDHistory_;

public:
    /// @brief 默认构造函数
    Head() = default;

    /// @brief 构造一个磁头
    /// @param diskID 磁头所在硬盘 ID
    /// @param diskSize 硬盘大小
    /// @param jumpCost 磁头执行 JUMP 操作消耗的令牌数
    /// @param unitID 磁头所在存储单元 ID
    /// @param historyLimit 历史记录上限
    /// @param actionHistory 磁头动作历史
    /// @param tokenCostHistory 磁头令牌消耗历史
    Head(
        int diskID,
        int diskSize,
        int jumpCost,
        int unitID = 0,
        int historyLimit = 2000,
        std::deque<HeadActions> actionHistory = {HeadActions::PASS},
        std::deque<int> tokenCostHistory = {1},
        std::deque<int> unitIDHistory = {0}
    );

    /// @brief 获取磁头所在硬盘 ID
    /// @return 磁头所在硬盘 ID
    int getDiskID() const;

    /// @brief 设置磁头所在硬盘 ID
    /// @param diskID 磁头所在硬盘 ID
    void setDiskID(int diskID);

    /// @brief 获取磁头所在存储单元 ID
    /// @return 磁头所在存储单元 ID
    int getUnitID() const;

    /// @brief 设置磁头所在存储单元 ID
    /// @param unitID 磁头所在存储单元 ID
    void setUnitID(int unitID);

    /// @brief 获取磁头执行 JUMP 操作消耗的令牌数
    /// @return 磁头执行 JUMP 操作消耗的令牌数
    int getJumpCost() const;

    /// @brief 设置磁头执行 JUMP 操作消耗的令牌数
    /// @param jumpCost 磁头执行 JUMP 操作消耗的令牌数
    void setJumpCost(int jumpCost);

    /// @brief 获取硬盘大小
    /// @return 硬盘大小
    int getDiskSize() const;

    /// @brief 设置硬盘大小
    /// @param diskSize 硬盘大小
    void setDiskSize(int diskSize);

    /// @brief 获取历史记录上限
    /// @return 历史记录上限
    int getHistoryLimit() const;

    /// @brief 设置历史记录上限
    /// @param historyLimit 历史记录上限
    void setHistoryLimit(int historyLimit);

    /// @brief 获取磁头动作历史
    /// @return 磁头动作历史
    const std::deque<HeadActions>& getActionHistory() const;

    /// @brief 获取磁头动作历史
    /// @return 磁头动作历史
    std::deque<HeadActions>& getActionHistory();

    /// @brief 获取磁头最后一个动作
    /// @return 磁头最后一个动作
    HeadActions getLastAction() const;

    /// @brief 获取磁头令牌消耗历史
    /// @return 磁头令牌消耗历史
    const std::deque<int>& getTokenCostHistroy() const;

    /// @brief 获取磁头令牌消耗历史
    /// @return 磁头令牌消耗历史
    std::deque<int>& getTokenCostHistroy();

    /// @brief 获取磁头最后一个动作的令牌消耗
    /// @return 磁头最后一个动作的令牌消耗
    int getLastTokenCost() const;

    /// @brief 获取磁头位置历史记录
    /// @return 磁头位置历史记录
    const std::deque<int>& getUnitIDHistory() const;

    /// @brief 获取磁头位置历史记录
    /// @return 磁头位置历史记录
    std::deque<int>& getUnitIDHistory();
    
    /// @brief 获取磁头最后一个历史位置
    /// @return 磁头最后一个历史位置
    int getLastUnitID() const;

    /// @brief 限制历史记录大小
    void limitHistory();

    /// @brief 添加历史记录
    /// @param action 磁头动作
    /// @param cost 动作消耗
    /// @param position 执行动作后的位置
    void pushBackHistory(HeadActions action, int cost, int position);

    /// @brief 删除历史记录
    void popBackHistory();

    /// @brief 磁头执行 JUMP 操作
    /// @param unitID 目标存储单元位置
    int actJump(int unitID);

    /// @brief 磁头执行 PASS 操作
    int actPass();

    /// @brief 磁头执行 READ 操作
    int actRead();
    
    /// @brief 磁头执行 撤销 操作
    int actUndo();

    /// @brief 获取磁头执行 READ 操作的令牌消耗
    /// @return 磁头执行 READ 操作的令牌消耗
    int getCurrentReadCost() const;

    /// @brief 设置扫描起始存储单元 ID
    /// @param unitID 扫描起始存储单元 ID
    void setScanStartUnitID(int unitID);

    /// @brief 获取扫描起始存储单元 ID
    /// @return 扫描起始存储单元 ID
    int getScanStartUnitID() const;

    /// @brief 设置扫描终止存储单元 ID
    /// @param unitID 扫描终止存储单元 ID
    void setScanEndUnitID(int unitID);

    /// @brief 获取扫描终止存储单元 ID
    /// @return 扫描终止存储单元 ID
    int getScanEndUnitID() const;
};