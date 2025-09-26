#include "Partition.hpp"

Partition::Partition(int startUnitID, int size, int tag) :
    startUnitID_(startUnitID),
    size_(size),
    freeUnits_(size),
    tag_(tag) {

}

int Partition::getStart() const {
    return startUnitID_;
}

int Partition::getEnd() const {
    return startUnitID_ + size_;
}

int Partition::getSize() const {
    return size_;
}

int Partition::getFreeUnits() const {
    return freeUnits_;
}

int Partition::getTag() const {
    return tag_;
}

void Partition::minusFreeUnits(int value) {
    freeUnits_ -= value;
}

void Partition::plusFreeUnits(int value) {
    freeUnits_ += value;
}