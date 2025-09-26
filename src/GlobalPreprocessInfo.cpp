#include "GlobalPreprocessInfo.hpp"

GlobalPreprocessInfo::GlobalPreprocessInfo() :
    numFrames_(0),
    numTags_(0),
    numDisks_(0),
    numUnitsPerDisk_(0),
    tokenLimitPerHead_(0),
    segmentSize_(1800),
    numSegments_(0),
    numDelete_(0, std::vector<int>(0, 0)),
    numWrite_(0, std::vector<int>(0, 0)),
    numRead_(0, std::vector<int>(0, 0)) {

}

GlobalPreprocessInfo::GlobalPreprocessInfo(int numFrames, int numTags, int numDisks, int numUnitsPerDisk, int tokenLimitPerHead, int maxSwaps, int segmentSize) : 
    numFrames_(numFrames),
    numTags_(numTags),
    numDisks_(numDisks),
    numUnitsPerDisk_(numUnitsPerDisk),
    tokenLimitPerHead_(tokenLimitPerHead),
    maxSwaps_(maxSwaps),
    segmentSize_(segmentSize),
    numSegments_((numFrames + segmentSize - 1) / segmentSize),
    numDelete_(numTags, std::vector<int>(numSegments_, 0)),
    numWrite_(numTags, std::vector<int>(numSegments_, 0)),
    numRead_(numTags, std::vector<int>(numSegments_, 0)) {

}

void GlobalPreprocessInfo::computeRatio() {
    numReadSum_ = std::vector<int>(numSegments_, 0);
    numReadRatio_ = std::vector<std::vector<double>>(numTags_, std::vector<double>(numSegments_, 0));
    for (int seg = 0; seg < numSegments_; ++seg) {
        for (int tag = 0; tag < numTags_; ++tag) {
            numReadSum_[seg] += numRead_[tag][seg];
        }
        for (int tag = 0; tag < numTags_; ++tag) {
            numReadRatio_[tag][seg] =  static_cast<double>(numRead_[tag][seg]) / numReadSum_[seg];
        }
    }
    // for (int tag = 0; tag < numTags_; ++tag) {
    //     for (int seg = 0; seg < numSegments_; ++seg) {
    //         if (seg > 0) std::cerr << ", ";
    //         std::cerr << numReadRatio_[tag][seg];
    //     }
    //     std::cerr << std::endl;
    // }
}

int GlobalPreprocessInfo::getNumReadSum(int seg) {
    if (numReadRatio_.empty()) {
        computeRatio();
    }
    return numReadSum_[seg];
}

double GlobalPreprocessInfo::getReadRatio_TagSeg(int tag, int seg) {
    if (numReadRatio_.empty()) {
        computeRatio();
    }
    return numReadRatio_[tag][seg];
}

std::vector<std::vector<double>> GlobalPreprocessInfo::getReadRatio() {
    if (numReadRatio_.empty()) {
        computeRatio();
    }
    return numReadRatio_;
}

int GlobalPreprocessInfo::getNumFrames() const {
    return numFrames_;
}

void GlobalPreprocessInfo::setNumFrames(int numFrames) {
    numFrames_ = numFrames;
}

int GlobalPreprocessInfo::getNumTags() const {
    return numTags_;
}

void GlobalPreprocessInfo::setNumTags(int numTags) {
    numTags_ = numTags;
}

int GlobalPreprocessInfo::getNumDisks() const {
    return numDisks_;
}

void GlobalPreprocessInfo::setNumDisks(int numDisks) {
    numDisks_ = numDisks;
}

int GlobalPreprocessInfo::getNumUnitsPerDisk() const {
    return numUnitsPerDisk_;
}

void GlobalPreprocessInfo::setNumUnitsPerDisk(int numUnitsPerDisk) {
    numUnitsPerDisk_ = numUnitsPerDisk;
}

int GlobalPreprocessInfo::getTokenLimitPerHead() const {
    return tokenLimitPerHead_;
}

void GlobalPreprocessInfo::setTokenLimitPerHead(int tokenLimitPerHead) {
    tokenLimitPerHead_ = tokenLimitPerHead;
}

int GlobalPreprocessInfo::getMaxSwaps() const {
    return maxSwaps_;
}

void GlobalPreprocessInfo::setMaxSwaps(int maxSwaps) {
    maxSwaps_ = maxSwaps;
}

int GlobalPreprocessInfo::getSegmentSize() const {
    return segmentSize_;
}

void GlobalPreprocessInfo::setSegmentSize(int segmentSize) {
    segmentSize_ = segmentSize;
    numSegments_ = (numFrames_ + segmentSize_ - 1) / segmentSize_;
}

int GlobalPreprocessInfo::getNumSegments() const {
    return numSegments_;
}

const std::vector<std::vector<int>>& GlobalPreprocessInfo::getNumDelete() const {
    return numDelete_;
}

std::vector<std::vector<int>>& GlobalPreprocessInfo::getNumDelete() {
    return numDelete_;
}

void GlobalPreprocessInfo::setNumDelete(const std::vector<std::vector<int>>& numDelete) {
    numDelete_ = numDelete;
}

void GlobalPreprocessInfo::setNumDelete(std::vector<std::vector<int>>&& numDelete) {
    numDelete_ = std::move(numDelete);
}

const std::vector<std::vector<int>>& GlobalPreprocessInfo::getNumWrite() const {
    return numWrite_;
}

std::vector<std::vector<int>>& GlobalPreprocessInfo::getNumWrite() {
    return numWrite_;
}

void GlobalPreprocessInfo::setNumWrite(const std::vector<std::vector<int>>& numWrite) {
    numWrite_ = numWrite;
}

void GlobalPreprocessInfo::setNumWrite(std::vector<std::vector<int>>&& numWrite) {
    numWrite_ = std::move(numWrite);
}

const std::vector<std::vector<int>>& GlobalPreprocessInfo::getNumRead() const {
    return numRead_;
}

std::vector<std::vector<int>>& GlobalPreprocessInfo::getNumRead() {
    return numRead_;
}

void GlobalPreprocessInfo::setNumRead(const std::vector<std::vector<int>>& numRead) {
    numRead_ = numRead;
}

void GlobalPreprocessInfo::setNumRead(std::vector<std::vector<int>>&& numRead) {
    numRead_ = std::move(numRead);
}

std::string GlobalPreprocessInfo::toString() const {
    std::ostringstream oss;
    oss << "numFrames: " << numFrames_
        << ", numTags: " << numTags_
        << ", numDisks: " << numDisks_
        << ", numUnitsPerDisk: " << numUnitsPerDisk_
        << ", tokenLimitPerHead: " << tokenLimitPerHead_
        << "\nsegmentSize: " << segmentSize_
        << ", numSegments: " << numSegments_
        << "\nnumDelete: \n";
    for (const auto& row : numDelete_) {
        for (int val : row) {
            oss << val << " ";
        }
        oss << "\n";
    }
    oss << "numWrite: \n";
    for (const auto& row : numWrite_) {
        for (int val : row) {
            oss << val << " ";
        }
        oss << "\n";
    }
    oss << "numRead: \n";
    for (const auto& row : numRead_) {
        for (int val : row) {
            oss << val << " ";
        }
        oss << "\n";
    }
    return oss.str();
}

std::istream& operator>>(std::istream& is, GlobalPreprocessInfo& info) {
    int numFrames;
    int numTags;
    int numDisks;
    int numUnitsPerDisk;
    int tokenLimitPerHead;
    int maxSwaps;

    // 读取基本字段
    if (!(is >> numFrames >> numTags >> numDisks >> numUnitsPerDisk >> tokenLimitPerHead >> maxSwaps)) {
        is.setstate(std::ios::failbit);     // 标记输入失败
        return is;
    }

    // 初始化目标对象
    info = GlobalPreprocessInfo(numFrames, numTags, numDisks, numUnitsPerDisk, tokenLimitPerHead, maxSwaps);

    // 辅助函数：读取二维向量
    auto readMatrix = [&](std::vector<std::vector<int>>& matrix) {
        for (int tag = 0; tag < numTags; ++tag) {
            std::string line;
            std::getline(is >> std::ws, line);  // 跳过前导空白并读取一行

            if (line == "-1") {
                break;      // 结束标记
            }

            std::istringstream iss(line);
            std::vector<int> row;
            int value;
            
            while (iss >> value) {
                row.push_back(value);
            }

            if (row.size() != info.getNumSegments()) {
                is.setstate(std::ios::failbit);     // 数据格式错误
                return;
            }

            matrix[tag] = std::move(row);             // 使用移动语义减少拷贝
        }
    };

    // 读取 numDelete_
    readMatrix(info.getNumDelete());

    // 读取 numWrite_
    readMatrix(info.getNumWrite());

    // 读取numRead_
    readMatrix(info.getNumRead());

    return is;
}

