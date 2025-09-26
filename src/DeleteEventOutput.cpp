#include "DeleteEventOutput.hpp"

int DeleteEventOutput::getNumAbort() const {
    return abortRequestIDs_.size();
}

const std::vector<int>& DeleteEventOutput::getAbortRequestIDs() const {
    return abortRequestIDs_;
}

void DeleteEventOutput::addAbortRequestID(int reqID) {
    abortRequestIDs_.push_back(reqID);
}

void DeleteEventOutput::setAbortRequestIDs(std::vector<int>&& abortRequestIDs) {
    abortRequestIDs_ = std::move(abortRequestIDs);
}

std::ostream& operator<<(std::ostream& os, const DeleteEventOutput& deleteEventOutput) {
    // 输出被取消请求的数量
    int numAbort = deleteEventOutput.getNumAbort();
    os << numAbort << std::endl;

    // 输出被取消的请求 ID
    const std::vector<int>& abortRequestIDs = deleteEventOutput.getAbortRequestIDs();
    for (int i = 0; i < numAbort; ++i) {
        os << abortRequestIDs[i] << std::endl;
    }

    return os;
}
