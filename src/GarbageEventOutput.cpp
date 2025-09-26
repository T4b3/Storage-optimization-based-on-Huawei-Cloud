#include "GarbageEventOutput.hpp"


const std::vector<std::vector<std::pair<int, int>>>& GarbageEventOutput::getSwapTable() const {
    return swapTable_;
}

void GarbageEventOutput::setSwapTable(std::vector<std::vector<std::pair<int, int>>>&& swapTable) {
    swapTable_ = std::move(swapTable);
}

std::ostream& operator<<(std::ostream& os, const GarbageEventOutput& garbageEventOutput) {
    os << "GARBAGE COLLECTION" << std::endl;

    const std::vector<std::vector<std::pair<int, int>>>& swapTable = garbageEventOutput.getSwapTable();
    int numDisks = swapTable.size();

    for (int diskID = 0; diskID < numDisks; ++diskID) {
        int numSwap = swapTable[diskID].size();
        os << numSwap << std::endl;
        for (int i = 0; i < numSwap; ++i) {
            os << swapTable[diskID][i].first + 1 << " " << swapTable[diskID][i].second + 1 << std::endl;
        }
    } 

    return os;
}