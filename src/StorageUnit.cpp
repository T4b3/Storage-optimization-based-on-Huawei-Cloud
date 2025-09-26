#include "StorageUnit.hpp"

StorageUnit::StorageUnit() : 
    objectID_(0),
    blockID_(0),
    status_(StorageUnitStatus::FREE) {

}

StorageUnit::StorageUnit(int objectID, int blockID, StorageUnitStatus status) :
    objectID_(objectID),
    blockID_(blockID),
    status_(status) {

}

int StorageUnit::getObjectID() const {
    return objectID_;
}

void StorageUnit::setObjectID(int objectID) {
    objectID_ = objectID;
}

int StorageUnit::getBlockID() const {
    return blockID_;
}

void StorageUnit::setBlockID(int blockID) {
    blockID_ = blockID;
}

StorageUnitStatus StorageUnit::getStatus() const {
    return status_;
}

void StorageUnit::setStatus(StorageUnitStatus status) {
    status_ = status;
}

void StorageUnit::write(int objectID, int blockID) {
    objectID_ = objectID;
    blockID_ = blockID;
    status_ = StorageUnitStatus::OCCUPIED;
}

void StorageUnit::free() {
    // objectID_ = 0;
    // blockID_ = 0;
    status_ = StorageUnitStatus::FREE;
}