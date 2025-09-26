#include "Disk.hpp"

Disk::Disk(int diskID, int diskSize, std::vector<Head>&& headList, std::vector<Partition>&& partitionList) :
    id_(diskID),
    storageUnitList_(diskSize),
    headList_(std::move(headList)),
    partitionList_(std::move(partitionList)) {

    // 初始化分区列表索引表
    for (int i = 0; i < partitionList_.size(); ++i) {
        int partTag = partitionList_[i].getTag();
        tagPartitionMap_[partTag] = i;
    }
    orderedSize_ = partitionList_[partitionList_.size() - 2].getStart();
}

int Disk::getID() const {
    return id_;
}

const std::vector<StorageUnit>& Disk::getUnitList() const {
    return storageUnitList_;
}

std::vector<StorageUnit>& Disk::getUnitList() {
    return storageUnitList_;
}

const std::vector<Head>& Disk::getHeadList() const {
    return headList_;
}

std::vector<Head>& Disk::getHeadList() {
    return headList_;
}

const Head& Disk::getHead(int headID) const {
    return headList_[headID];
}

Head& Disk::getHead(int headID) {
    return headList_[headID];
}

const std::vector<Partition> Disk::getPartitionList() const {
    return partitionList_;
}

std::vector<Partition> Disk::getPartitionList() {
    return partitionList_;
}

const Partition& Disk::getTagPartition(int tag) {
    // 未进行安全检查
    return partitionList_[tagPartitionMap_[tag]];
}

void Disk::freeUnit(int unitID) {
    storageUnitList_[unitID].free();
}

int Disk::getTagPartitionFreeUnits(int tag) {
    if (tagPartitionMap_.find(tag) == tagPartitionMap_.end()) return 1000000;

    // 获取标签对应分区在列表中的下标
    int idx = tagPartitionMap_[tag];

    // 获取标签对应的分区
    const Partition& part = partitionList_[idx];

    return part.getFreeUnits();
}

void Disk::plusFreeUnits(int tag, int size) {
    // 获取标签对应分区在列表中的下标，未做安全检查
    int idx = tagPartitionMap_[tag];

    // 获取标签对应的分区
    Partition& part = partitionList_[idx];

    part.plusFreeUnits(size);
}

std::vector<int> Disk::continuousWrite(const Object& object) {
    // 获取对象 ID
    int ojbID = object.getID();

    // 获取对象标签
    int objTag = object.getTag();

    // 获取对象大小
    int objSize = object.getSize();

    // 获取对应分区下标
    int partIdx = tagPartitionMap_[objTag];

    // 获取对应分区
    Partition& part = partitionList_[partIdx];

    // 获取对应分区起始存储单元与终止存储单元
    int startUnit = part.getStart();
    int endUnit = part.getEnd();

    // 连续空闲存储单元计数
    int continuousCnt = 0;

    // 遍历分区存储单元寻找写入空间
    // int startPrevUnit = startUnit - 1;
    // if (startPrevUnit < 0) {
    //     startPrevUnit += orderedSize_;
    // }
    for (int unitID = startUnit; unitID < endUnit; ++unitID) {
        if (storageUnitList_[unitID].getStatus() == StorageUnitStatus::FREE) {
            if (++continuousCnt == objSize) {
                std::vector<int> writeResult;
                for (int blkID = 0; blkID < objSize; ++blkID) {
                    storageUnitList_[unitID - blkID].write(ojbID, blkID);
                    writeResult.push_back(unitID - blkID);
                }
                part.minusFreeUnits(objSize);
                return writeResult;
            }
        } else {
            continuousCnt = 0;
        }
    }

    // 不存在可用连续空间返回空数组
    return std::vector<int>();
}

std::vector<int> Disk::discreteWrite(const Object& object) {
    // 获取对象 ID
    int objID = object.getID();

    // 获取对象标签
    int objTag = object.getTag();

    // 获取对象大小
    int objSize = object.getSize();

    // 获取对应分区下标，未进行安全检查
    int partIdx = tagPartitionMap_[objTag];

    // 获取对应分区
    Partition& part = partitionList_[partIdx];

    // 分区空间不足返回空数组
    // if (part.getFreeUnits() < objSize) return std::vector<int>();
    

    // 获取对应分区起始存储单元与终止存储单元
    int startUnit = part.getStart();
    int endUnit = part.getEnd();

    // 遍历分区存储单元寻找写入空间
    int blkID = 0;
    std::vector<int> writeResult;
    for (int unitID = startUnit; unitID < endUnit; ++unitID) {
        if (storageUnitList_[unitID].getStatus() == StorageUnitStatus::FREE) {
            storageUnitList_[unitID].write(objID, blkID);
            writeResult.push_back(unitID);
            if (++blkID == objSize) {
                part.minusFreeUnits(objSize);
                return writeResult;
            }
        }
    }
    // for (int unitID = 0; unitID < startUnit; ++unitID) {
    //     if (storageUnitList_[unitID].getStatus() == StorageUnitStatus::FREE) {
    //         storageUnitList_[unitID].write(objID, blkID);
    //         writeResult.push_back(unitID);
    //         if (++blkID == objSize) {
    //             part.minusFreeUnits(objSize);
    //             return writeResult;
    //         }
    //     }
    // }

    // 写入失败返回空数组
    for (int unitID : writeResult) {
        storageUnitList_[unitID].free();
    }
    return std::vector<int>();
}

std::vector<int> Disk::discreteWriteInGarbageBuffer(const Object& object) {
    // 获取对象 ID
    int ojbID = object.getID();

    // 获取对象标签
    int objTag = object.getTag();

    // 获取对象大小
    int objSize = object.getSize();

    // 获取对应分区下标，未进行安全检查
    int partIdx = tagPartitionMap_[-2];

    // 获取对应分区
    Partition& part = partitionList_[partIdx];

    // 分区空间不足返回空数组
    // if (part.getFreeUnits() < objSize) return std::vector<int>();

    // 获取对应分区起始存储单元与终止存储单元
    int startUnit = part.getStart();
    int endUnit = part.getEnd();
    // std::cerr << "startUnit " << startUnit << " endUnit " << endUnit << std::endl;

    // 遍历分区存储单元寻找写入空间
    int blkID = 0;
    std::vector<int> writeResult;
    for (int unitID = startUnit; unitID < endUnit; ++unitID) {
        // std::cerr << "unitID=" << unitID << std::endl;
        if (storageUnitList_[unitID].getStatus() == StorageUnitStatus::FREE) {
            storageUnitList_[unitID].write(ojbID, blkID);
            writeResult.push_back(unitID);
            if (++blkID == objSize) {
                part.minusFreeUnits(objSize);
                return writeResult;
            }
        }
    }

    // 写入失败返回空数组
    for (int unitID : writeResult) {
        storageUnitList_[unitID].free();
    }
    return std::vector<int>();
}

std::vector<int> Disk::discreteWriteUnorder(const Object& object) {
    // 获取对象 ID
    int ojbID = object.getID();

    // 获取对象标签
    int objTag = object.getTag();

    // 获取对象大小
    int objSize = object.getSize();

    // 获取对应分区下标，未进行安全检查
    int partIdx = tagPartitionMap_[-1];

    // 获取对应分区
    Partition& part = partitionList_[partIdx];

    // 分区空间不足返回空数组
    // if (part.getFreeUnits() < objSize) return std::vector<int>();

    // 获取对应分区起始存储单元与终止存储单元
    int startUnit = part.getStart();
    int endUnit = part.getEnd();
    // std::cerr << "startUnit " << startUnit << " endUnit " << endUnit << std::endl;

    // 遍历分区存储单元寻找写入空间
    int blkID = 0;
    std::vector<int> writeResult;
    for (int unitID = endUnit - 1; unitID >= 0; --unitID) {
        // std::cerr << "unitID=" << unitID << std::endl;
        if (storageUnitList_[unitID].getStatus() == StorageUnitStatus::FREE) {
            storageUnitList_[unitID].write(ojbID, blkID);
            writeResult.push_back(unitID);
            if (++blkID == objSize) {
                part.minusFreeUnits(objSize);
                return writeResult;
            }
        }
    }

    // 写入失败返回空数组
    for (int unitID : writeResult) {
        storageUnitList_[unitID].free();
    }
    return std::vector<int>();
}

int Disk::getOrderedSize() const {
    return orderedSize_;
}

const StorageUnit& Disk::getUnit(int unitID) const {
    return storageUnitList_[unitID];
}

StorageUnit& Disk::getUnit(int unitID) {
    return storageUnitList_[unitID];
}
