#include "DeleteEventInput.hpp"

DeleteEventInput::DeleteEventInput(int numDelete, std::vector<int>& deleteObjectIDs) :
    numDelete_(numDelete),
    deleteObjectIDs_(deleteObjectIDs) {

}

int DeleteEventInput::getNumDelete() const {
    return numDelete_;
}

const std::vector<int>& DeleteEventInput::getDeleteObjectIDs() const {
    return deleteObjectIDs_;
}

std::istream& operator>>(std::istream& is, DeleteEventInput& deleteEventInput) {
    
    // 读取删除对象的数量
    int numDelete;
    if (!(is >> numDelete)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    // 读取删除对象的 ID 列表
    std::vector<int> deleteObjectIDs(numDelete);
    for (int i = 0; i < numDelete; ++i) {
        std::cin >> deleteObjectIDs[i];
    }

    // 初始化删除事件输入对象
    deleteEventInput = DeleteEventInput(numDelete, deleteObjectIDs);

    return is;
}

