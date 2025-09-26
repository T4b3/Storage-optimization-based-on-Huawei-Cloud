#pragma once

/// @brief 存储单元状态枚举类
enum class StorageUnitStatus {
    FREE,       // 空闲
    OCCUPIED    // 已分配
};

/// @brief 存储单元类
class StorageUnit {
private:
    /// @brief 存储对象 ID
    int objectID_;

    /// @brief 存储对象块 ID
    int blockID_;

    /// @brief 存储单元状态
    StorageUnitStatus status_;

public:
    /// @brief 使用默认构造函数
    StorageUnit();

    /// @brief 构造一个存储单元
    /// @param objectID 存储对象 ID
    /// @param blockID 存储对象块 ID
    /// @param status 存储单元状态
    StorageUnit(int objectID, int blockID, StorageUnitStatus status);

    /// @brief 获取存储对象 ID
    /// @return 存储对象 ID
    int getObjectID() const;

    /// @brief 设置存储对象 ID
    /// @param objectID 存储对象 ID
    void setObjectID(int objectID);

    /// @brief 获取存储对象块 ID
    /// @return 存储对象块 ID
    int getBlockID() const;

    /// @brief 设置存储对象块 ID
    /// @param blockID 存储对象块 ID
    void setBlockID(int blockID);

    /// @brief 获取存储单元状态
    /// @return 存储单元状态
    StorageUnitStatus getStatus() const;

    /// @brief 设置存储单元状态
    /// @param status 存储单元状态
    void setStatus(StorageUnitStatus status);

    /// @brief 写入对象
    /// @param objectID 对象 ID
    /// @param blockID 对象块 ID
    void write(int objectID, int blockID);

    /// @brief 释放存储单元
    void free();
};