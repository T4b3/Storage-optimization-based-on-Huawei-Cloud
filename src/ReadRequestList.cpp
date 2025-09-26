#include "ReadRequestList.hpp"

void ReadRequestList::addRequest(const ReadRequest& req) {
    requestMap_[req.getObjectID()].push_back(req);              // 拷贝请求
}

void ReadRequestList::addRequest(ReadRequest&& req) {
    requestMap_[req.getObjectID()].push_back(std::move(req));   // 转移请求的所有权
}

void ReadRequestList::removeTimeoutRequest(int currentTime, int timeLimit, ReadRequestList& timeoutList) {
    for (auto it = requestMap_.begin(); it != requestMap_.end(); ) {
        auto& requests = it->second;

        // 从队列头部移除所有超时请求，并将其添加到目标列表中
        while (!requests.empty() && currentTime - requests.front().getOccurrenceTime() > timeLimit) {
            timeoutList.addRequest(std::move(requests.front()));
            requests.pop_front();
        }

        // 如果队列为空，则移除该对象 ID 的条目
        if (requests.empty()) {
            it = requestMap_.erase(it);     // erase 返回下一个有效的迭代器
        } else {
            ++it;                           // 继续处理下一个对象 ID
        }
    }
}

void ReadRequestList::moveRequestsForObject(int objID, ReadRequestList& abortedList) {
    auto it = requestMap_.find(objID);      // 查找指定对象 ID 的请求队列
    if (it == requestMap_.end()) return;    // 如果没有找到该对象 ID，直接返回

    auto& requests = it->second;

    for (auto reqIt = requests.begin(); reqIt != requests.end(); ) {
        abortedList.addRequest(std::move(*reqIt));      // 将请求转移到目标列表中
        reqIt = requests.erase(reqIt);                  // 移除请求并更新迭代器
    }
}

void ReadRequestList::processRequests(int objID, int bitPosition, ReadRequestList& completedList) {
    auto it = requestMap_.find(objID);      // 查找指定对象 ID 的请求队列
    if (it == requestMap_.end()) return;    // 如果没有找到该对象 ID，直接返回

    auto& requests = it->second;

    // 使用 remove_if 和 erase 批量处理已完成的请求
    auto newEnd = std::remove_if(requests.begin(), requests.end(), [&](ReadRequest& req) {
        req.updateCompletionStatus(bitPosition, true);
        if (req.isCompleted()) {
            completedList.addRequest(std::move(req));
            return true; // 标记为需要移除
        }
        return false; // 不需要移除
    });

    // 批量删除已完成的请求
    requests.erase(newEnd, requests.end());

    // 如果队列为空，则移除该对象 ID 的条目
    if (requests.empty()) {
        requestMap_.erase(it);
    }
}

int ReadRequestList::getTotalRequestCount() const {
    int totalCount = 0;

    for (const auto& [objID, requests] : requestMap_) {
        totalCount += requests.size();  // 累加每个对象的请求队列大小
    }

    return totalCount;
}

bool ReadRequestList::empty() const {
    return requestMap_.empty();
}

std::vector<int> ReadRequestList::getAllRequestID() const {
    std::vector<int> reqIDList;
    for (auto it : requestMap_) {
        int objID = it.first;
        const std::deque<ReadRequest>& reqDeque = it.second;
        for (const ReadRequest& req : reqDeque) {
            reqIDList.push_back(req.getRequestID());
        }
    }
    return reqIDList;
}

std::deque<ReadRequest>& ReadRequestList::getObjectReadRequestDeque(int objID) {
    // 未进行安全检查
    return requestMap_[objID];
}

double ReadRequestList::getRequestScores(int currentTime, const std::vector<double>& f, const std::vector<double>& g, const std::unordered_map<int, Object>& objMap) {
    double score = 0.0;
    for (const auto& [objID, reqDeque] : requestMap_) {
        int objSize = objMap.find(objID)->second.getSize();
        for (const auto& req : reqDeque) {
            int reqTime = req.getOccurrenceTime();
            int timeDiff = currentTime - reqTime;
            score += f[timeDiff] * g[objSize];
        }
    }
    return score;
}

void ReadRequestList::clear() {
    requestMap_.clear();
}
