#pragma once

class ReadRequest {
private:
    int requestID_;            // 请求本身的 ID
    int objectID_;             // 请求对象的 ID
    int occurrenceTime_;       // 请求发生的时间
    int completionStatus_;     // 请求的完成情况

public:
    /// @brief 构造一个请求实例
    /// @param reqID 请求本身的 ID
    /// @param objID 请求对象的 ID
    /// @param time 请求发生的时间
    /// @param status 请求的完成情况
    ReadRequest(int reqID, int objID, int time, int status = 0xFFFFFFFF);

    /// @brief 获取请求本身的 ID
    /// @return 请求本身的 ID
    inline int getRequestID() const {
        return requestID_;
    }

    /// @brief 设置请求本身的 ID
    /// @param reqID 请求本身的 ID
    void setRequestID(int reqID);

    /// @brief 获取请求对象的 ID
    /// @return 请求对象的 ID
    inline int getObjectID() const {
        return objectID_;
    }

    /// @brief 设置请求对象的 ID
    /// @param objID 请求对象的 ID
    void setObjectID(int objID);

    /// @brief 获取请求发生的时间
    /// @return 请求发生的时间
    inline int getOccurrenceTime() const {
        return occurrenceTime_;
    }

    /// @brief 设置请求发生的时间
    /// @param time 请求发生的时间
    void setOccurrenceTime(int time);

    /// @brief 获取请求的完成情况（真实数值）
    /// @return 请求的完成情况（真实数值）
    inline int getCompletionStatus() const {
        return completionStatus_;
    }

    /// @brief 设置请求的完成情况（真实数值）
    /// @param status 请求的完成情况（真实数值）
    void setCompletionStatus(int status);

    /// @brief 获取请求的完成情况（指定位）
    /// @return 请求的完成情况（指定位）
    bool isBitCompleted(int bit) const;

    /// @brief 设置请求的完成情况（指定位）
    /// @param bit 请求的完成情况（指定位）
    void updateCompletionStatus(int bitPosition, bool isCompleted);

    /// @brief 获取请求的完成情况（布尔值）
    /// @return 请求的完成情况（布尔值）
    bool isCompleted() const;
};