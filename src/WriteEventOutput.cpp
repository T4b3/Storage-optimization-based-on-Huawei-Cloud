#include "WriteEventOutput.hpp"

const std::vector<int>& WriteEventOutput::getObjectIDs() const {
    return objectIDs_;
}

const std::vector<std::vector<ReplicaInfo>>& WriteEventOutput::getWriteInfos() const {
    return writeInfos_;
}

void WriteEventOutput::addObjectID(int objID) {
    objectIDs_.push_back(objID);
    writeInfos_.push_back(std::vector<ReplicaInfo>());
}

void WriteEventOutput::addReplicaInfo(ReplicaInfo& repInfo) {
    writeInfos_.back().push_back(repInfo);
}

std::ostream& operator<<(std::ostream& os, const WriteEventOutput& writeEventOutput) {
    const std::vector<int>& objectIDs = writeEventOutput.getObjectIDs();
    const std::vector<std::vector<ReplicaInfo>>& writeInfos = writeEventOutput.getWriteInfos();

    int numWrite = objectIDs.size();
    if (numWrite == 0) return os;
    int numReps = writeInfos[0].size();
    for (int i = 0; i < numWrite; ++i) {
        // 输出写入对象的 ID
        os << objectIDs[i] << std::endl;
        // 按副本输出
        for (int j = 0; j < numReps; ++j) {
            // 输出副本所在硬盘 ID
            os << writeInfos[i][j].getDisk() + 1;
            // 输出副本块所在存储单元 ID
            for (int k = 0; k < writeInfos[i][j].getUnits().size(); ++k) {
                os << " " << writeInfos[i][j].getUnits()[k] + 1;
            }
            os << std::endl;
        }
    }

    return os;
}
