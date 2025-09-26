#include "ReadEventOutput.hpp"

const std::vector<std::vector<std::string>>& ReadEventOutput::getActionTable() const {
    return actionTable_;
}

void ReadEventOutput::setActionTable(std::vector<std::vector<std::string>>&& actionTable) {
    actionTable_ = std::move(actionTable);
}

const std::vector<int>& ReadEventOutput::getCompletedRequestList() const {
    return completedRequestList_;
}

void ReadEventOutput::addCompletedRequest(int reqID) {
    completedRequestList_.push_back(reqID);
}

const std::vector<int>& ReadEventOutput::getBusyRequestList() const {
    return busyRequestList_;
}

void ReadEventOutput::addBusyRequest(int reqID) {
    busyRequestList_.push_back(reqID);
}

void ReadEventOutput::setCompletedRequest(std::vector<int>&& completedRequestList) {
    completedRequestList_ = std::move(completedRequestList);
}

void ReadEventOutput::setBusyRedquest(std::vector<int>&& busyRequestList) {
    busyRequestList_ = std::move(busyRequestList);
}

std::ostream& operator<<(std::ostream& os, const ReadEventOutput& readEventOutput) {

    const std::vector<std::vector<std::string>>& actionTable = readEventOutput.getActionTable();
    int numDisks = actionTable.size();
    for (int diskID = 0; diskID < numDisks; ++diskID) {
        os << actionTable[diskID][0] << std::endl;
        os << actionTable[diskID][1] << std::endl;
    }

    const std::vector<int>& completedRequestList = readEventOutput.getCompletedRequestList();
    int numCompletedRequests = completedRequestList.size();
    os << numCompletedRequests << std::endl;
    for (int i = 0; i < numCompletedRequests; ++i) {
        os << completedRequestList[i] << std::endl;
    }

    const std::vector<int>& busyRequestList = readEventOutput.getBusyRequestList();
    int numBusyRequests = busyRequestList.size();
    os << numBusyRequests << std::endl;
    for (int i = 0; i < numBusyRequests; ++i) {
        os << busyRequestList[i] << std::endl;
    }

    return os;
}

