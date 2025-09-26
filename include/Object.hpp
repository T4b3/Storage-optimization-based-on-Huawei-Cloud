#pragma once
#include <stdexcept>

class Object {
private:
    int id_;       // 对象的 ID
    int size_;     // 对象的大小，必须为非负数
    int tag_;      // 对象的标签

public:
    /// @brief 默认构造函数
    Object() = default;

    /// @brief 构造一个对象实例
    /// @param id 对象的 ID
    /// @param size 对象的大小
    /// @param tag 对象的标签
    Object(int id, int size, int tag);

    /// @brief 获取对象的 ID
    /// @return 对象的 ID
    inline int getID() const {
        return id_;
    }

    /// @brief 设置对象的 ID
    /// @param id 对象的 ID
    void setID(int id);

    /// @brief 获取对象的大小
    /// @return 对象的大小
    inline int getSize() const {
        return size_;
    }

    /// @brief 设置对象的大小
    /// @param size 对象的大小
    void setSize(int size);

    /// @brief 获取对象的标签
    /// @return 对象的标签
    inline int getTag() const {
        return tag_;
    }

    /// @brief 设置对象的标签
    /// @param tag 对象的标签
    void setTag(int tag);
}; 