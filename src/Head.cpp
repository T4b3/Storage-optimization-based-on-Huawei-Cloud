#include "Head.hpp"

Head::Head(
    int diskID,
    int diskSize,
    int jumpCost,
    int unitID, 
    int historyLimit,
    std::deque<HeadActions> actionHistory,
    std::deque<int> tokenCostHistory,
    std::deque<int> unitIDHistory
) :
    diskID_(diskID),
    diskSize_(diskSize),
    jumpCost_(jumpCost),
    unitID_(unitID),
    historyLimit_(historyLimit),
    actionHistory_(actionHistory),
    tokenCostHistory_(tokenCostHistory),
    unitIDHistory_(unitIDHistory) {

}

int Head::getDiskID() const {
    return diskID_;
}

void Head::setDiskID(int diskID) {
    diskID_ = diskID;
}

int Head::getUnitID() const {
    return unitID_;
}

void Head::setUnitID(int unitID) {
    unitID_ = unitID;
}

int Head::getJumpCost() const {
    return jumpCost_;
}

void Head::setJumpCost(int jumpCost) {
    jumpCost_ = jumpCost;
}

int Head::getDiskSize() const {
    return diskSize_;
}

void Head::setDiskSize(int diskSize) {
    diskSize_ = diskSize;
}

int Head::getHistoryLimit() const {
    return historyLimit_;
}

void Head::setHistoryLimit(int historyLimit) {
    historyLimit_ = historyLimit;
}

const std::deque<HeadActions>& Head::getActionHistory() const {
    return actionHistory_;
}

std::deque<HeadActions>& Head::getActionHistory() {
    return actionHistory_;
}

HeadActions Head::getLastAction() const {
    return actionHistory_.back();
}

const std::deque<int>& Head::getTokenCostHistroy() const {
    return tokenCostHistory_;
}

std::deque<int>& Head::getTokenCostHistroy() {
    return tokenCostHistory_;
}

int Head::getLastTokenCost() const {
    return tokenCostHistory_.back();
}

const std::deque<int>& Head::getUnitIDHistory() const {
    return unitIDHistory_;
}

std::deque<int>& Head::getUnitIDHistory() {
    return unitIDHistory_;
}

int Head::getLastUnitID() const {
    return unitIDHistory_.back();
}

void Head::limitHistory() {
    if (actionHistory_.size() > historyLimit_) {
        actionHistory_.pop_front();
    }
    if (tokenCostHistory_.size() > historyLimit_) {
        tokenCostHistory_.pop_front();
    }
    if (unitIDHistory_.size() > historyLimit_) {
        unitIDHistory_.pop_front();
    }
}

void Head::pushBackHistory(HeadActions action, int cost, int position) {
    actionHistory_.push_back(action);
    tokenCostHistory_.push_back(cost);
    unitIDHistory_.push_back(position);
}

void Head::popBackHistory() {
    // 未进行安全检查
    actionHistory_.pop_back();
    tokenCostHistory_.pop_back();
    unitIDHistory_.pop_back();
}

int Head::actJump(int unitID) {
    // 调整磁头位置
    unitID_ = unitID;

    // 记录操作历史
    pushBackHistory(HeadActions::JUMP, jumpCost_, unitID_);

    // 限制操作历史大小
    limitHistory();

    return jumpCost_;
}

int Head::actPass() {
    // 调整磁头位置
    unitID_ = (unitID_ + 1) % diskSize_;

    // 记录操作历史
    pushBackHistory(HeadActions::PASS, 1, unitID_);

    // 限制操作历史大小
    limitHistory();

    return 1;
}

int Head::actRead() {
    // 调整磁头位置
    unitID_ = (unitID_ + 1) % diskSize_;

    // 记录操作历史
    int currCost = getCurrentReadCost();
    pushBackHistory(HeadActions::READ, currCost, unitID_);

    // 限制操作历史大小
    limitHistory();

    return currCost;
}

int Head::actUndo() {
    int undoCost = getLastTokenCost();

    popBackHistory();
    unitID_ = getLastUnitID();

    return undoCost;
}

int Head::getCurrentReadCost() const {
    if (getLastAction() != HeadActions::READ) return 64;
    int prevCost = getLastTokenCost();
    int currCost = std::max(16, static_cast<int>(std::ceil(prevCost * 0.8)));
    return currCost;
}

void Head::setScanStartUnitID(int unitID) {
    scanStartUnitID_ = unitID;
}

int Head::getScanStartUnitID() const {
    return scanStartUnitID_;
}

void Head::setScanEndUnitID(int unitID) {
    scanEndUnitID_ = unitID;
}

int Head::getScanEndUnitID() const {
    return scanEndUnitID_;
}