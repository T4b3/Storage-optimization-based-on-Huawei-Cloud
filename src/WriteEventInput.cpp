#include "WriteEventInput.hpp"

WriteEventInput::WriteEventInput(int numWrite, std::vector<Object>& writeObjectInfos) :
    numWrite_(numWrite),
    writeObjectInfos_(writeObjectInfos) {

}

int WriteEventInput::getNumWrite() const {
    return numWrite_;
}

const std::vector<Object>& WriteEventInput::getWriteObjectInfos() const {
    return writeObjectInfos_;
}

std::istream& operator>>(std::istream& is, WriteEventInput& writeEventInput) {

    // 读取写入对象的数量
    int numWrite;
    if (!(is >> numWrite)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    // 读取写入对象的信息列表
    std::vector<Object> writeObjectInfos(numWrite);
    for (int i = 0; i < numWrite; ++i) {
        int id, size, tag;
        is >> id >> size >> tag;
        writeObjectInfos[i].setID(id);
        writeObjectInfos[i].setSize(size);
        writeObjectInfos[i].setTag(tag - 1);
    }

    // 初始化写入事件输入对象
    writeEventInput = WriteEventInput(numWrite, writeObjectInfos);

    return is;
}