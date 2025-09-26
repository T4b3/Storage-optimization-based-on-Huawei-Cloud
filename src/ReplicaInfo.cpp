#include "ReplicaInfo.hpp"

ReplicaInfo::ReplicaInfo(int disk, const std::vector<int>& units, bool inGarbageBuffer)
    : disk_(disk), units_(units), inGarbageBuffer_(inGarbageBuffer) {}

ReplicaInfo::ReplicaInfo(int disk, std::vector<int>&& units, bool inGarbageBuffer)
    : disk_(disk), units_(std::move(units)), inGarbageBuffer_(inGarbageBuffer) {}

int ReplicaInfo::getDisk() const {
    return disk_;
}

bool ReplicaInfo::getInGarbageBuffer() const {
    return inGarbageBuffer_;
}

void ReplicaInfo::setDisk(int disk) {
    disk_ = disk;
}

const std::vector<int>& ReplicaInfo::getUnits() const {
    return units_;
}

void ReplicaInfo::setUnits(const std::vector<int>& units) {
    units_ = units;
}

void ReplicaInfo::setUnits(std::vector<int>&& units) {
    units_ = std::move(units);
}

void ReplicaInfo::setInGarbageBuffer(bool flag) {
    inGarbageBuffer_ = flag;
}