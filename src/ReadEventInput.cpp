#include "ReadEventInput.hpp"

ReadEventInput::ReadEventInput(int numRead, std::vector<std::pair<int, int>>& readRequestList) :
    numRead_(numRead), 
    readRequestList_(readRequestList) {

}

int ReadEventInput::getNumRead() const {
    return numRead_;
}

const std::vector<std::pair<int, int>>& ReadEventInput::getReadRequestList() const {
    return readRequestList_;
}

std::istream& operator>>(std::istream& is, ReadEventInput& readEventInput) {

    // 读取写入对象的数量
    int numRead;
    if (!(is >> numRead)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    // 读取写入对象的信息列表
    std::vector<std::pair<int, int>> readRequestList(numRead);
    for (int i = 0; i < numRead; ++i) {
        int reqID, objID;
        is >> readRequestList[i].first >> readRequestList[i].second;
    }

    // 初始化写入事件输入对象
    readEventInput = ReadEventInput(numRead, readRequestList);

    return is;
}