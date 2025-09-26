#include "ReadRequest.hpp"

ReadRequest::ReadRequest(int reqID, int objID, int time, int status) :
    requestID_(reqID),
    objectID_(objID),
    occurrenceTime_(time),
    completionStatus_(status) {

}

void ReadRequest::setRequestID(int reqID) {
    requestID_ = reqID;
}

void ReadRequest::setObjectID(int objID) {
    objectID_ = objID;
}

void ReadRequest::setOccurrenceTime(int time) {
    occurrenceTime_ = time;
}

void ReadRequest::setCompletionStatus(int status) {
    completionStatus_ = status;
}


bool ReadRequest::isBitCompleted(int bitPosition) const {
    return (completionStatus_ & (1 << bitPosition)) != 0;
}

void ReadRequest::updateCompletionStatus(int bitPosition, bool isCompleted) {
    if (isCompleted) {
        completionStatus_ |= (1 << bitPosition);    // 将某一位设置为 1
    } else {
        completionStatus_ &= ~(1 << bitPosition);   // 将某一位设置为 0
    }
}

bool ReadRequest::isCompleted() const {
    return completionStatus_ == 0xFFFFFFFF;
}