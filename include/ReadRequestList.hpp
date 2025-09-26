#pragma once

#include <unordered_map>
#include <deque>
#include <algorithm>
#include <vector>

#include "ReadRequest.hpp"
#include "Object.hpp"


class ReadRequestList {
private:
    // 使用 unordered_map 存储每个对象 ID 对应的请求队列
    std::unordered_map<int, std::deque<ReadRequest>> requestMap_;

public:
    /// @brief 添加一个请求，函数将从请求中解析指定对象 ID，随后将其添加至指定队列（左值引用版本）
    /// @param req 要添加的请求
    void addRequest(const ReadRequest& req);

    /// @brief 添加一个请求，函数将从请求中解析指定对象 ID，随后将其添加至指定队列（右值引用版本）
    /// @param req 要添加的请求
    void addRequest(ReadRequest&& req);

    /// @brief 获取请求队列（const 版本）
    /// @return 请求队列
    inline const std::unordered_map<int, std::deque<ReadRequest>>& getRequestMap() const {
        return requestMap_;
    }

    /// @brief 获取请求队列（const 版本）
    /// @return 请求队列
    inline std::unordered_map<int, std::deque<ReadRequest>>& getRequestMap() {
        return requestMap_;
    }

    /// @brief 移除所有超时的请求，并将被移除的请求转移到目标 ReadRequestList 中
    /// @param currentTime 当前时间
    /// @param timeLimit 响应时间限制
    /// @param timeoutList 用于存储被移除请求的目标 ReadRequestList 
    void removeTimeoutRequest(int currentTime, int timeLimit, ReadRequestList& timeoutList);

    /// @brief 移除指定对象 ID 的所有请求，并将被移除的请求转移到目标 ReadRequestList 中
    /// @param objID 对象 ID
    /// @param abortedList 用于存储被移除请求的目标 ReadRequestList 
    void moveRequestsForObject(int objID, ReadRequestList& abortedList);

    /// @brief 批量处理某个对象的请求队列，并将完成的请求转移到目标 ReadRequestList 中
    /// @param objID 对象 ID
    /// @param bitPosition 用于设置 completionStatus_ 的位信息
    /// @param completedList 用于存储已完成请求的目标 ReadRequestList
    void processRequests(int objID, int bitPosition, ReadRequestList& completedList);

    /// @brief 统计 ReadRequestList 中的总请求数量
    /// @return 总请求数量
    int getTotalRequestCount() const;

    /// @brief 判断队列是否为空
    /// @return true 表示队列为空
    bool empty() const;

    /// @brief 获取所有请求 ID
    /// @return 所有请求 ID 的列表
    std::vector<int> getAllRequestID() const;

    /// @brief 获取指定对象的请求队列
    /// @param objID 对象 ID
    /// @return 请求队列
    std::deque<ReadRequest>& getObjectReadRequestDeque(int objID);

    /// @brief 获取请求队列的得分
    /// @param currentTime 当前时间
    /// @return 得分
    double getRequestScores(int currentTime, const std::vector<double>& f, const std::vector<double>& g, const std::unordered_map<int, Object>& objMap);

    /// @brief 清空所有请求
    void clear();

};
