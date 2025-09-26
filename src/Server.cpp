#include "Server.hpp"

Server::Server(GlobalPreprocessInfo&& info) :
    info_(std::move(info)),
    f(106, 0.0),
    g(6, 0.0),
    h(106, 0.0),
    diskBusyList_(info_.getNumDisks(), false) {
    
    std::vector<std::vector<Partition>> partitionTable = generatePartitionTable();

    std::cerr << "Disk size " << info.getNumUnitsPerDisk() << std::endl;
    for (int i = 0; i < partitionTable.size(); ++i) {
        for (int j = 0; j < partitionTable[i].size(); ++j) {
            std::cerr << "Disk " << i << " Start " << partitionTable[i][j].getStart() << " End " << partitionTable[i][j].getEnd() << " Size " << partitionTable[i][j].getSize() << " Tag " << partitionTable[i][j].getTag() << std::endl;
        }
    }

    int diskSize = info_.getNumUnitsPerDisk();
    int numHeads = 2;
    int jumpCost = info_.getTokenLimitPerHead();
    for (int diskID = 0; diskID < info_.getNumDisks(); ++diskID) {
        std::vector<Head> headList(numHeads, Head(diskID, diskSize, jumpCost));
        std::vector<Partition> partitionList = partitionTable[diskID];
        diskList_.push_back(Disk(diskID, diskSize, std::move(headList), std::move(partitionList)));
    }
    for (int diskID = 0; diskID < info_.getNumDisks(); ++diskID) {
        diskList_[diskID].getHeadList()[0].setScanStartUnitID(0);
        diskList_[diskID].getHeadList()[0].setScanEndUnitID(0);
        diskList_[diskID].getHeadList()[1].setScanStartUnitID(0);
        diskList_[diskID].getHeadList()[1].setScanEndUnitID(0);
    }

    // 初始化分数时间系数
    for (int x = 0; x <= 10; ++x) {
        f[x] = 1.0 - 0.005 * x;
    }
    for (int x = 11; x <= 105; ++x) {
        f[x] = 1.05 - 0.01 * x;
    }

    // 初始化分数对象大小系数
    for (int size = 0; size <= 5; ++size) {
        g[size] = (size + 1) * 0.5;
    }

    // 初始化繁忙惩罚系数
    for (int x = 0; x <= 105; ++x) {
        h[x] = x / 105.0;
    }

    initializeActMemo();
}

void Server::frameInitialize(int currentFrame) {
    // 同步服务器时间
    currentFrame_ = currentFrame;

    // 确定每个硬盘的响应类别
    if ((currentFrame - 1) % 1800 == 0) {
        // 初始化每个硬盘的标签响应表
        responseTable_ = std::vector<std::set<int>>(info_.getNumDisks());

        // 获取当前时段
        int currentSeg = currentFrame / 1800;

        // 遍历硬盘
        for (int diskID = 0; diskID < info_.getNumDisks(); ++diskID) {
            // 该硬盘的存储标签
            std::vector<int> tags;

            // 标签在该时段内的读取请求数量
            std::vector<int> numTagRead;

            // 获取标签
            for (const Partition& part : diskList_[diskID].getPartitionList()) {
                // 跳过垃圾缓存区与无序存储区
                if (part.getTag() == -1) continue;
                if (part.getTag() == -2) continue;
                tags.push_back(part.getTag());
                numTagRead.push_back(info_.getNumRead()[part.getTag()][currentSeg]);
            }

            // 按读取请求数量降序排序标签，排序结果存储在 indices 数组中
            std::vector<int> indices(tags.size());
            for (int i = 0; i < indices.size(); ++i) {
                indices[i] = i;
            }
            sort(indices.begin(), indices.end(), [&numTagRead](int idx1, int idx2) {
                return numTagRead[idx1] > numTagRead[idx2];
            });

            // // 打印排序结果
            // std::cerr << "Frame " << currentFrame_ << " Seg " << currentSeg << " Disk " << diskID << std::endl;
            // for (int i = 0; i < indices.size(); ++i) {
            //     if (i > 0) std::cerr << ",";
            //     std::cerr << numTagRead[indices[i]] << "(" << tags[indices[i]] << ")";
            // }
            // std::cerr << std::endl;

            // 若检测到高峰，确保硬盘最多响应几类标签
            bool peakFlag = numTagRead[indices[0]] > 100000;
            if (peakFlag) {
                // 置位繁忙标记
                diskBusyList_[diskID] = true;

                // 添加的非高峰标签数量
                int numNPeakTag = 0;

                // 添加的高峰标签数量
                int numPeakTag = 0;

                // 取高优先标签作为硬盘的响应标签表
                for (int i = 0; i < 6; ++i) {
                    responseTable_[diskID].insert(tags[indices[i]]);

                    // 确保垃圾标签不会超过两类
                    if (numTagRead[indices[i]] < 100000) {
                        ++numNPeakTag;
                        if (numPeakTag == 1 && numNPeakTag >= 4) break;    // 1 3
                        if (numPeakTag >= 2 && numNPeakTag >= 2) break;    // 2 2
                    } else {
                        ++numPeakTag;
                    }
                }

            } else {
                // 复位繁忙标记
                diskBusyList_[diskID] = false;

                // 添加所有标签至响应标签表
                for (int tag : tags) {
                    responseTable_[diskID].insert(tag);
                    responseTable_[diskID].insert(-1);
                    responseTable_[diskID].insert(-2);
                }
            }

            // 打印硬盘响应的标签
            // std::cerr << "Frame " << currentFrame_ << " Seg " << currentSeg << " Disk " << diskID << std::endl;
            // for (auto tag : responseTable_[diskID]) {
            //     std::cerr << " " << tag;
            // }
            // std::cerr << std::endl;

        }
    }

    
    // 打印某时间片的无序区可用单元数量
    // if (currentFrame == 0) {
    //     int numDisks = info_.getNumDisks();
    //     for (int diskID = 0; diskID < numDisks; ++diskID) {
    //         if (diskID > 0) std::cerr << ", ";
    //         std::cerr << diskList_[diskID].getTagPartitionFreeUnits(-1);
    //     }
    //     std::cerr << std::endl;
    // }

    // if ((currentFrame_ + 10) % 1800 == 0) {
    //     for (int diskID = 0; diskID < info_.getNumDisks(); ++diskID) {
    //         for (int headID = 0; headID < 2; ++headID) {
    //             std::cerr << "Disk " << diskID << " Head " << headID << " jumpCnt " << jumpCnt[diskID][headID] << " passCnt " << passCnt[diskID][headID] << " readCnt " << readCnt[diskID][headID] << std::endl;
    //         }
    //     }
    // }
    
    // if ((currentFrame_ + 10) % 1800 == 0) {
    //     std::cerr << "Frame " << currentFrame_ << std::endl;
    //     for (int diskID = 0; diskID < info_.getNumDisks(); ++diskID) {
    //         for (const auto& part : diskList_[diskID].getPartitionList()) {
    //             std::cerr << "Disk " << diskID << " Part remain " << part.getFreeUnits() << " Tag " << part.getTag() << std::endl;
    //         }
    //     }
    // }

    // if ((currentFrame_ + 0) % 1800 == 0 || currentFrame_ == info_.getNumFrames() + 104 || (currentFrame_ >= 1801 && currentFrame_ < 1807)) {
    //     std::cerr << "Frame " << currentFrame_ << " TimeoutScore " << timeoutScore << " TimeoutAmount " << timeoutReqList.size() << std::endl;
    //     for (const std::pair<int, int>& timeoutReq : timeoutReqList) {
    //         std::cerr << "Object " << timeoutReq.first << " Request " << timeoutReq.second << std::endl;
    //     }

    //     boost::multiprecision::cpp_dec_float_50 scoreSum = 0;
    //     for (int diskID = 0; diskID < info_.getNumDisks(); ++diskID) {
    //         std::cerr << "Frame " << currentFrame_ << " Disk " << diskID << " Score " << diskScores[diskID] << std::endl;
    //         scoreSum += diskScores[diskID];
    //     }
    //     std::cerr << std::fixed << std::setprecision(4) << "Total score " << scoreSum;
    //     std::cerr << " Completed Requests " << numCompeleted << std::endl;
        
    // }
}

DeleteEventOutput Server::deleteEvent(DeleteEventInput& deleteInput) {
    DeleteEventOutput deleteResult;

    // 取消请求列表
    ReadRequestList canceledRequestList;

    // 获取删除对象 ID 列表
    const std::vector<int>& objIDList = deleteInput.getDeleteObjectIDs();

    // 遍历删除对象 ID 列表
    for (const int objID : objIDList) {

        // 获取副本列表，未进行安全检查
        const std::vector<ReplicaInfo>& repInfoList = replicaListMap_[objID];

        // 遍历副本列表
        int repCnt = 0;
        for (const ReplicaInfo& repInfo : repInfoList) {

            // 获取副本所在硬盘 ID
            int diskID = repInfo.getDisk();

            // 获取副本所在存储单元 ID 列表
            const std::vector<int>& unitIDList = repInfo.getUnits();

            // 遍历存储单元 ID 列表
            for (int unitID : unitIDList) {
                
                // 释放存储单元
                diskList_[diskID].freeUnit(unitID);
                
            }
            
            if (repCnt == 0) {
                if (repInfo.getInGarbageBuffer()) {
                    diskList_[diskID].plusFreeUnits(-2, objectMap_[objID].getSize());
                } else {
                    diskList_[diskID].plusFreeUnits(objectMap_[objID].getTag(), objectMap_[objID].getSize());
                }
            } else {
                diskList_[diskID].plusFreeUnits(-1, objectMap_[objID].getSize());
            }
            ++repCnt;
        }

        // 删除副本列表索引表的内容
        replicaListMap_.erase(objID);

        objectMap_.erase(objID);
        garbageBufferMap_.erase(objID);

        // 将未完成的请求转移至已取消请求列表
        pendingRequestList_.moveRequestsForObject(objID, canceledRequestList);
    }

    // 添加至输出
    deleteResult.setAbortRequestIDs(std::move(canceledRequestList.getAllRequestID()));

    return deleteResult;
}

WriteEventOutput Server::writeEvent(WriteEventInput& writeInput) {
    WriteEventOutput writeResult;

    // 获取写入对象列表
    const std::vector<Object>& objList = writeInput.getWriteObjectInfos();

    // 获取硬盘数量
    int numDisks = info_.getNumDisks();

    // 遍历写入对象
    for(const Object& obj : objList) {
        // 获取写入对象 ID
        int objID = obj.getID();

        // 获取写入对象标签
        int objTag = obj.getTag();

        // 获取写入对象大小
        int objSize = obj.getSize();

        // 记录写入对象 ID 至结果
        writeResult.addObjectID(objID);
        
        // 记录对象至对象索引表
        objectMap_[objID] = obj;



        // 第一副本写入有序区
        std::vector<std::pair<int, int>> diskTagPartRemain;
        for (int diskID = 0; diskID < numDisks; ++diskID) {
            int partRemain = diskList_[diskID].getTagPartitionFreeUnits(objTag);
            if (partRemain == 1000000) continue;
            diskTagPartRemain.push_back(std::make_pair(diskID, partRemain));
        }
        sort(diskTagPartRemain.begin(), diskTagPartRemain.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            return a.second > b.second;
        });
        // 写入成功标记
        bool writeSucc = false;
        // 写入硬盘标记
        int rep0DiskID = -1;
        // 尝试连续写入
        for (int i = 0; i < diskTagPartRemain.size() && !writeSucc; ++i) {
            int diskID = diskTagPartRemain[i].first;
            // 尝试连续写入
            std::vector<int> continousWriteRes = diskList_[diskID].continuousWrite(obj);
            // 若写入成功
            if (!continousWriteRes.empty()) {
                // 成功标记与硬盘标记
                writeSucc = true;
                rep0DiskID = diskID;
                // 创建副本信息
                ReplicaInfo repInfo(diskID, std::move(continousWriteRes));
                // 副本列表索引表
                replicaListMap_[objID].push_back(repInfo);
                // 添加副本至结果
                writeResult.addReplicaInfo(repInfo);
            }
        }
        // 尝试离散写入
        for (int i = 0; i < diskTagPartRemain.size() && !writeSucc; ++i) {
            int diskID = diskTagPartRemain[i].first;
            // 尝试离散写入
            std::vector<int> discreteWriteRes = diskList_[diskID].discreteWrite(obj);
            // 若写入成功
            if (!discreteWriteRes.empty()) {
                // 成功标记与硬盘标记
                writeSucc = true;
                rep0DiskID = diskID;
                // 创建副本信息
                ReplicaInfo repInfo(diskID, std::move(discreteWriteRes));
                // 副本列表索引表
                replicaListMap_[objID].push_back(repInfo);
                // 添加副本至结果
                writeResult.addReplicaInfo(repInfo);
            }
        }
        // 写入垃圾缓存区
        for (int i = 0; i < diskTagPartRemain.size() && !writeSucc; ++i) {
            int diskID = diskTagPartRemain[i].first;
            // std::cerr << "Frame " << currentFrame_ << " Obj " << objID << " writing to garbage buffer in Disk " << diskID << std::endl;
            // 尝试离散写入
            std::vector<int> discreteWriteRes = diskList_[diskID].discreteWriteInGarbageBuffer(obj);
            // 若写入成功
            if (!discreteWriteRes.empty()) {
                // 成功标记与硬盘标记
                writeSucc = true;
                rep0DiskID = diskID;
                // 创建副本信息
                ReplicaInfo repInfo(diskID, std::move(discreteWriteRes), true);
                // 副本列表索引表
                replicaListMap_[objID].push_back(repInfo);
                // 添加副本至结果
                writeResult.addReplicaInfo(repInfo);
                // 添加至垃圾缓存索引表
                garbageBufferMap_.insert(std::make_pair(objID, repInfo));
            }
        }

        // 第二三副本写入无序区
        diskTagPartRemain.clear();
        for (int diskID = 0; diskID < numDisks; ++diskID) {
            if (diskID == rep0DiskID) continue;
            int partRemain = diskList_[diskID].getTagPartitionFreeUnits(-1);
            if (partRemain <= 0) continue;
            diskTagPartRemain.push_back(std::make_pair(diskID, partRemain));
        }
        sort(diskTagPartRemain.begin(), diskTagPartRemain.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            return a.second > b.second;
        });
        for (int i = 0, repID = 1; i < diskTagPartRemain.size() && repID < 3; ++i) {
            int diskID = diskTagPartRemain[i].first;
            // 尝试离散写入
            std::vector<int> discreteWriteRes = diskList_[diskID].discreteWriteUnorder(obj);
            // 若写入成功
            if (!discreteWriteRes.empty()) {
                // 成功标记与硬盘标记
                repID++;
                // 创建副本信息
                ReplicaInfo repInfo(diskID, std::move(discreteWriteRes));
                // 副本列表索引表
                replicaListMap_[objID].push_back(repInfo);
                // 添加副本至结果
                writeResult.addReplicaInfo(repInfo);
            }
        }
    }

    return writeResult;
}

std::vector<std::vector<std::vector<double>>> AreaScores(10, std::vector<std::vector<double>>(2, std::vector<double>(10000, 0.0)));
ReadEventOutput Server::readEvent(ReadEventInput& readInput, int currentFrame) {
    // 读取事件输出
    ReadEventOutput readResult;

    // 超时请求报繁忙
    ReadRequestList timeoutRequestList;
    pendingRequestList_.removeTimeoutRequest(currentFrame_, HYPER_TIMEOUT_THRESHOLD, timeoutRequestList);

    // 当前时段
    int seg = currentFrame_ / 1800;

    // 添加请求至未完成的读取请求列表
    const std::vector<std::pair<int, int>>& reqList = readInput.getReadRequestList();
    for (const std::pair<int, int>& req : reqList) {
        int reqID = req.first;
        int objID = req.second;
        int objTag = objectMap_[objID].getTag();

        // 检测繁忙请求
        // 若第一副本所在硬盘无法处理则上报繁忙
        const ReplicaInfo& firstRep = replicaListMap_[objID].front();
        if (responseTable_[firstRep.getDisk()].find(objTag) == responseTable_[firstRep.getDisk()].end()) {
            timeoutRequestList.addRequest(ReadRequest(reqID, objID, currentFrame_));
            continue;
        }

        // 获取对象属性，未进行安全检查
        const Object& obj = objectMap_[objID];
        int objSize = obj.getSize();
        // 创建服务器格式请求
        ReadRequest pendingReq(reqID, objID, currentFrame_);
        // 复位块完成情况标记
        for (int blk = 0; blk < objSize; ++blk) {
            pendingReq.updateCompletionStatus(blk, false);
        }
        pendingRequestList_.addRequest(std::move(pendingReq));
    }

    // 获取硬盘数量
    int numDisks = info_.getNumDisks();

    // 无请求直接返回
    if (pendingRequestList_.empty()) {
        // 构造无动作磁头表
        std::vector<std::vector<std::string>> actionTable(numDisks, std::vector<std::string>(2, "#"));

        // 无请求跳至最可能请求的tag    ********  jyy
        // 初始化每个硬盘的标签响应表
        // responseTable_ = std::vector<std::set<int>>(info_.getNumDisks());
        // // 获取当前时段
        // int currentSeg = currentFrame / 1800;

        // // 获取磁头数量
        // int numHeads = 2;

        // std::vector<std::vector<std::string>> actionTable(numDisks, std::vector<std::string>(2));

        //  // 遍历硬盘
        // for (int diskID = 0; diskID < info_.getNumDisks(); ++diskID) {
        //     // 该硬盘的存储标签
        //     std::vector<int> tags;

        //     // 标签在该时段内的读取请求数量
        //     std::vector<int> numTagRead;

        //     // 获取标签
        //     for (const Partition& part : diskList_[diskID].getPartitionList()) {
        //         // 跳过垃圾缓存区与无序存储区
        //         if (part.getTag() == -1) continue;
        //         if (part.getTag() == -2) continue;
        //         tags.push_back(part.getTag());
        //         numTagRead.push_back(info_.getNumRead()[part.getTag()][currentSeg]);
        //     }

        //     // 按读取请求数量降序排序标签，排序结果存储在 indices 数组中
        //     std::vector<int> indices(tags.size());
        //     for (int i = 0; i < indices.size(); ++i) {
        //         indices[i] = i;
        //     }
        //     sort(indices.begin(), indices.end(), [&numTagRead](int idx1, int idx2) {
        //         return numTagRead[idx1] > numTagRead[idx2];
        //     });

        //     // 获取磁头列表
        //     std::vector<Head>& headList = diskList_[diskID].getHeadList();
            
        //     actionTable[diskID][0] = "j " + std::to_string(diskList_[diskID].getPartitionList()[indices[0]].getStart() + 1);
        //     actionTable[diskID][1] = "j " + std::to_string(diskList_[diskID].getPartitionList()[indices[1]].getStart() + 1);
        //     diskList_[diskID].getHead(0).actJump(diskList_[diskID].getPartitionList()[indices[0]].getStart());
        //     diskList_[diskID].getHead(1).actJump(diskList_[diskID].getPartitionList()[indices[1]].getStart());
        // }
    //////////////////////////////////////////////////
        // 交接所有权至输出变量（磁头动作表）
        readResult.setActionTable(std::move(actionTable));

        // 交接所有权至输出变量（繁忙的请求列表）
        readResult.setBusyRedquest(std::move(timeoutRequestList.getAllRequestID()));
        return readResult;
    }


    // 构造磁头动作表
    std::vector<std::vector<std::string>> actionTable(numDisks, std::vector<std::string>(2));

    // 令牌消耗限制
    int tokenLimit = info_.getTokenLimitPerHead();

    // 暂存完成请求的队列
    ReadRequestList completedReqList;

    // 遍历硬盘
    for (int diskID = 0; diskID < numDisks; ++diskID) {

        // 获取磁头列表
        std::vector<Head>& headList = diskList_[diskID].getHeadList();

        // 获取存储单元列表
        std::vector<StorageUnit>& unitList = diskList_[diskID].getUnitList();

        // 获取磁头数量
        int numHeads = headList.size();

        // 遍历磁头
        for (int headID = 0; headID < numHeads; ++headID) {

            // 记录消耗令牌数
            int totalTokenCost = 0;

            // 获取磁头所在存储单元
            int headPostion = headList[headID].getUnitID();

            // 脱离任职区重定向
            if (headPostion >= diskList_[diskID].getHead(headID).getScanEndUnitID() || headPostion < diskList_[diskID].getHead(headID).getScanStartUnitID()) {
                setDiskHeadsArea(diskID, headID);
                if(diskList_[diskID].getHead(headID).getScanStartUnitID() - headPostion < info_.getTokenLimitPerHead() && diskList_[diskID].getHead(headID).getScanStartUnitID() > headPostion){
                    for (int i = 0; i < diskList_[diskID].getHead(headID).getScanStartUnitID() - headPostion; ++i){
                        totalTokenCost += headList[headID].actPass();
                        actionTable[diskID][headID].push_back('p');
                    }
                } else if (headPostion < diskList_[diskID].getHead(headID).getScanStartUnitID() || headPostion >= diskList_[diskID].getHead(headID).getScanEndUnitID()) {
                    totalTokenCost = headList[headID].actJump(diskList_[diskID].getHead(headID).getScanStartUnitID());
                    actionTable[diskID][headID] = "j " + std::to_string(diskList_[diskID].getHead(headID).getScanStartUnitID() + 1);
                    continue;
                }
            }

            // 剩余总分比不足提前跳   *******  jyy
            // 若剩余区域等于1/5 且 下一单元没有请求，则进行剩余总分比统计
            // if ( currentFrame > 18000 && currentFrame < 75000){
            //     // 参数在这
            //     if ((diskList_[diskID].getHead(headID).getScanEndUnitID() - headPostion) == (diskList_[diskID].getHead(headID).getScanEndUnitID() - diskList_[diskID].getHead(headID).getScanStartUnitID()) / 8){
            //         // std::cerr << "early jump1" << std::endl;
            //         // if(currentFrame>37800)
            //         // std::cerr << diskID << "    " << headPostion << std::endl;
            //         AreaScores[diskID][headID] = computeAreaScores(diskID, headPostion);
            //     }

            //     // std::cerr << "early jump2 " << "disk " << diskID << " head " << headID << " unit " << headPostion+1 << " score " << AreaScores[diskID][headID][headPostion + 1] << std::endl;
            //     // 参数在这
            //     int lostlength = diskList_[diskID].getHead(headID).getScanEndUnitID() - headPostion;
            //     if (AreaScores[diskID][headID][headPostion] < 1 && AreaScores[diskID][headID][headPostion] != 0 && isUnitNeedRead(diskID, headPostion) && lostlength > 5){    // 达到提前跳总分比，重新寻找最优分区
            //         // std::cerr << "early jump2" << std::endl;
            //         // 把剩下的单元报繁忙
            //         for (int unitID = headPostion + 1; unitID < diskList_[diskID].getHead(headID).getScanEndUnitID(); ++unitID){
            //             // 跳过无读取请求的存储单元
            //             if (!isUnitNeedRead(diskID, unitID)) continue;
            //             // 获取存储单元对象 ID
            //             int objID = diskList_[diskID].getUnit(unitID).getObjectID();
            //             // 移交该对象的所有请求到超时请求列表
            //             pendingRequestList_.moveRequestsForObject(objID, timeoutRequestList);
            //         }
            //         setDiskHeadsArea(diskID, headID);
            //         if (headPostion < diskList_[diskID].getHead(headID).getScanStartUnitID() || headPostion >= diskList_[diskID].getHead(headID).getScanEndUnitID()) {
            //             // if(currentFrame>37800) 
            //             // std::cerr << "frame " << currentFrame << " disk " << diskID << " jump to " << diskList_[diskID].getHead(headID).getScanStartUnitID() << " lostlength = " << lostlength << std::endl;
            //             // std::cerr << "AreaScores = " << AreaScores[diskID][headID][headPostion] << " " << AreaScores[diskID][headID][headPostion+1] << " " << AreaScores[diskID][headID][headPostion+2] << " " << std::endl;
            //             std::fill(AreaScores[diskID][headID].begin(), AreaScores[diskID][headID].end(), 0.0);    // 重置该分区
            //             totalTokenCost = headList[headID].actJump(diskList_[diskID].getHead(headID).getScanStartUnitID());
            //             actionTable[diskID][headID] = "j " + std::to_string(diskList_[diskID].getHead(headID).getScanStartUnitID() + 1);
            //             // std::cerr << "early jump3" << std::endl;
            //             continue;
            //         }
            //     }
            // }
            
            // 定义 READ 操作发生标记
            bool readHappendFlag = false;

            // 可读令牌消耗最大化
            while (totalTokenCost < tokenLimit) {
                // 获取磁头所在存储单元
                int headPostion = headList[headID].getUnitID();

                // 若磁头位置存储单元无需读取
                if (!isUnitNeedRead(diskID, headPostion)) {
                    // 获取磁头最后一次动作
                    HeadActions lastAct = headList[headID].getLastAction();

                    // 若最后一次动作为 PASS 或 JUMP
                    if (lastAct == HeadActions::PASS || lastAct == HeadActions::JUMP) {
                        // 执行 PASS 操作
                        if (totalTokenCost + 1 <= tokenLimit) {
                            totalTokenCost += headList[headID].actPass();
                            actionTable[diskID][headID].push_back('p');
                            continue;
                        } else {
                            break;
                        }
                    }

                    // 查看后续 16 个单元格（包括当前单元格）的读取要求
                    int situation = 0;
                    for (int future = 0; future < 20; ++future) {
                        if (isUnitNeedRead(diskID, (headPostion + future) % info_.getNumUnitsPerDisk())) {
                            situation |= (1 << future);
                        }
                    }

                    // 获取磁头最后一次动作消耗
                    int lastCost = headList[headID].getLastTokenCost();
                    int lastCostIdx = costToIdxMap_[lastCost];

                    // 应用读取策略
                    if (actMemo_[lastCostIdx][situation] == 'r') {
                        if (totalTokenCost + headList[headID].getCurrentReadCost() <= tokenLimit) {
                            totalTokenCost += headList[headID].actRead();
                            actionTable[diskID][headID].push_back('r');
                        } else {
                            break;
                        }
                    } else {
                        if (totalTokenCost + 1 <= tokenLimit) {
                            totalTokenCost += headList[headID].actPass();
                            actionTable[diskID][headID].push_back('p');
                            continue;
                        } else {
                            break;
                        }
                    }
                    
                    continue;
                }

                // 获取对象 ID 和对象块 ID
                int objID = diskList_[diskID].getUnit(headPostion).getObjectID();
                int blkID = diskList_[diskID].getUnit(headPostion).getBlockID();
                readHappendFlag = true;

                // 磁头 Read
                if (totalTokenCost + headList[headID].getCurrentReadCost() <= tokenLimit) {
                    // 处理读取请求
                    // pendingRequestList_.processRequests(objID, blkID, completedReqList);

                    // 处理读取请求（统计得分）
                    ReadRequestList compList;
                    pendingRequestList_.processRequests(objID, blkID, compList);
                    diskScores[diskID] += compList.getRequestScores(currentFrame_, f, g, objectMap_);
                    numCompeleted += compList.getTotalRequestCount();
                    compList.removeTimeoutRequest(currentFrame_, -1, completedReqList);

                    totalTokenCost += headList[headID].actRead();
                    actionTable[diskID][headID].push_back('r');
                } else {
                    break;
                }
            }

            // 若发生过读取事件，则结束该磁头
            if (readHappendFlag) continue;

            // 获取磁头所在存储单元
            int headPosition = headList[headID].getUnitID();

            // 任职区间内后向遍历至第一个需要读取的单元并 JUMP
            bool jumpCompletedFlag = false;
            // std::cerr << "!Frame " << currentFrame_ << " Disk " << diskID << " Head " << headID << " End " << diskList_[diskID].getHead(headID).getScanEndUnitID() << std::endl;
            for (int unitID = headPosition + 1; unitID < diskList_[diskID].getHead(headID).getScanEndUnitID(); ++unitID) {
                if (isUnitNeedRead(diskID, unitID) && headPostion < unitID) {
                    jumpCompletedFlag = true;
                    totalTokenCost = headList[headID].actJump(unitID);
                    // std::cerr << "@Frame " << currentFrame_ << " Disk " << diskID << " Head " << headID << " Jump " << unitID << std::endl;
                    actionTable[diskID][headID] = "j " + std::to_string(unitID + 1);
                    break;
                }
            }

            // 若剩余任职区间内成功 JUMP 则考虑下一个磁头
            if (jumpCompletedFlag) continue;

            // 若剩余任职区间内 JUMP 失败，重设任职区间
            setDiskHeadsArea(diskID, headID);
            if (headPostion < diskList_[diskID].getHead(headID).getScanStartUnitID() || headPostion >= diskList_[diskID].getHead(headID).getScanEndUnitID()) {
                if(diskList_[diskID].getHead(headID).getScanStartUnitID() - headPostion < info_.getTokenLimitPerHead() && diskList_[diskID].getHead(headID).getScanStartUnitID() > headPostion){
                    for (int i = 0; i < diskList_[diskID].getHead(headID).getScanStartUnitID() - headPostion; ++i){
                        if (totalTokenCost + 1 > tokenLimit) break;
                        totalTokenCost += headList[headID].actPass();
                        actionTable[diskID][headID].push_back('p');
                    }
                } else {
                    totalTokenCost = headList[headID].actJump(diskList_[diskID].getHead(headID).getScanStartUnitID());
                    actionTable[diskID][headID] = "j " + std::to_string(diskList_[diskID].getHead(headID).getScanStartUnitID() + 1);
                    continue;
                }
                // std::cerr << "@@Frame " << currentFrame_ << " Disk " << diskID << " Head " << headID << " Jump " << diskList_[diskID].getHead(headID).getScanStartUnitID() << std::endl;
                
            }

        }
    }

    // 删除后缀 p 补充磁头结束标识
    for (int diskID = 0; diskID < numDisks; ++diskID) {
        // 获取磁头列表
        std::vector<Head>& headList = diskList_[diskID].getHeadList();

        // 获取磁头数量
        int numHeads = headList.size();

        for (int headID = 0; headID < numHeads; ++headID) {
            if (actionTable[diskID][headID][0] == 'j') {
                // jumpCnt[diskID][headID]++;
                continue;
            } 
            // else {
            //     for (char act : actionTable[diskID][headID]) {
            //         if (act == 'p') {
            //             passCnt[diskID][headID]++;
            //         } else {
            //             readCnt[diskID][headID]++;
            //         }
            //     }
            // }

            // while (!actionTable[diskID][headID].empty() && actionTable[diskID][headID].back() == 'p') {
            //     actionTable[diskID][headID].pop_back();
            //     headList[headID].actUndo();
            // }

            actionTable[diskID][headID].push_back('#');
        }
    }


    // 硬盘处理标签外请求报繁忙  更改生效时间
    if ((currentFrame_ - 1) % 1800 == 0) {
        // 每个硬盘单独处理
        for (int diskID = 0; diskID < numDisks; ++diskID) {

            // 计算硬盘有序区存储单元的分数
            std::vector<double> scs = computeDiskScores(diskID);

            // 计算前缀和
            std::vector<double> scsPrefixSum(scs.size(), 0.0);
            scsPrefixSum[0] = scs[0];
            for (int i = 1; i < scs.size(); ++i) {
                scsPrefixSum[i] = scsPrefixSum[i - 1] + scs[i];
            }

            // 计算每个分区的分数，并记录标签
            std::vector<double> partScsList(diskList_[diskID].getPartitionList().size() - 2);
            std::vector<double> partTagList(diskList_[diskID].getPartitionList().size() - 2);
            for (int i = 0; i < partScsList.size(); ++i) {
                // 获取分区标签
                int partTag = diskList_[diskID].getPartitionList()[i].getTag();
                partTagList[i] = partTag;

                // 若分区为无序区，则赋值无穷正分，因为只考虑第一副本
                if (partTag == -1) {
                    partScsList[i] = 1e10;
                    continue;
                }

                // 获取分区起始终止点
                int partStart = diskList_[diskID].getPartitionList()[i].getStart();
                int partEnd = diskList_[diskID].getPartitionList()[i].getEnd();
                int partSize = diskList_[diskID].getPartitionList()[i].getSize();

                // 计算分区分数
                partScsList[i] = scsPrefixSum[partEnd - 1] - (partStart > 0 ? scsPrefixSum[partStart - 1] : 0);
                partScsList[i] /= partSize;

            }

            // 排序用标签
            std::vector<int> indices(diskList_[diskID].getPartitionList().size() - 2);
            for (int i = 0; i < indices.size(); ++i) {
                indices[i] = i;
            }

            // 分数升序排序
            sort(indices.begin(), indices.end(), [&partScsList](int idx1, int idx2) {
                return partScsList[idx1] < partScsList[idx2];
            });

            // 输出排序后的分区
            // if ((currentFrame_ - 1) % 1800 == 0) {
            //     std::cerr << "Frame " << currentFrame_ << " Disk " << diskID << " (Partition Tag : Score) ";
            //     for (int i = 0; i < indices.size(); ++i) {
            //         if (i > 0) std::cerr << ",";
            //         std::cerr << "(" << partTagList[indices[i]] << ", " << partScsList[indices[i]] << ")";
            //     }
            //     std::cerr << std::endl;
            // }

            // 跳过非繁忙硬盘
            if (!diskBusyList_[diskID]) continue;

            // 遍历硬盘有序区的所有标签
            for (int i = 0; i < indices.size() - HYPER_RESPONSE_TAG_NUM; ++i) {
                int clearTag = partTagList[i];

                // 跳过硬盘响应的标签类型
                if (responseTable_[diskID].find(clearTag) != responseTable_[diskID].end()) continue;

                // 遍历区间
                for (int unitID = diskList_[diskID].getTagPartition(clearTag).getStart(); unitID < diskList_[diskID].getTagPartition(clearTag).getEnd(); ++unitID) {
                    // 若遇见磁头则结束该区间的报繁忙请求
                    if (diskList_[diskID].getHead(0).getUnitID() == unitID) break;
                    if (diskList_[diskID].getHead(1).getUnitID() == unitID) break;

                    // 跳过无读取请求的存储单元
                    if (!isUnitNeedRead(diskID, unitID)) continue;

                    // 获取存储单元对象 ID
                    int objID = diskList_[diskID].getUnit(unitID).getObjectID();

                    // 移交该对象的所有请求到超时请求列表
                    pendingRequestList_.moveRequestsForObject(objID, timeoutRequestList);
                }
            }
            // for (const Partition& part : diskList_[diskID].getPartitionList()) {
            //     // 跳过无序存储区
            //     if (part.getTag() == -1) continue;

            //     // 跳过硬盘响应的标签类型
            //     if (responseTable_[diskID].find(part.getTag()) != responseTable_[diskID].end()) continue;

            //     // 遍历区间
            //     for (int unitID = part.getStart(); unitID < part.getEnd(); ++unitID) {
            //         // 若遇见磁头则结束该区间的报繁忙请求
            //         if (diskList_[diskID].getHead(0).getUnitID() == unitID) break;
            //         if (diskList_[diskID].getHead(1).getUnitID() == unitID) break;

            //         // 跳过无读取请求的存储单元
            //         if (!isUnitNeedRead(diskID, unitID)) continue;

            //         // 获取存储单元对象 ID
            //         int objID = diskList_[diskID].getUnit(unitID).getObjectID();

            //         // 移交该对象的所有请求到超时请求列表
            //         pendingRequestList_.moveRequestsForObject(objID, timeoutRequestList);
            //     }
            // }
        }
    }

    // 交接所有权至输出变量（磁头动作表）
    readResult.setActionTable(std::move(actionTable));

    // 交接所有权至输出变量（完成的请求列表）
    readResult.setCompletedRequest(std::move(completedReqList.getAllRequestID()));

    // 交接所有权至输出变量（繁忙的请求列表）
    readResult.setBusyRedquest(std::move(timeoutRequestList.getAllRequestID()));


    // 计算超时/繁忙请求的数量和失分
    for (auto& [objID, reqDeque] : timeoutRequestList.getRequestMap()) {
        for (auto& req : reqDeque) {
            int frameDiff = currentFrame_ - req.getOccurrenceTime();
            int objSize = objectMap_[objID].getSize();
            timeoutScore += h[frameDiff] * g[objSize];
            timeoutReqList.push_back(std::make_pair(objID, req.getRequestID()));
        }
    }

    // 输出硬盘得分与总得分
    if ((currentFrame_ + 0) % 1800 == 0) {
        std::cerr << "Frame " << currentFrame_ << " TimeoutScore " << timeoutScore << " TimeoutAmount " << timeoutReqList.size() << std::endl;
        // for (const std::pair<int, int>& timeoutReq : timeoutReqList) {
        //     std::cerr << "Object " << timeoutReq.first << " Request " << timeoutReq.second << std::endl;
        // }

        double scoreSum = 0;
        for (int diskID = 0; diskID < info_.getNumDisks(); ++diskID) {
            std::cerr << "Frame " << currentFrame_ << " Disk " << diskID << " Score " << diskScores[diskID] << std::endl;
            scoreSum += diskScores[diskID];
        }
        std::cerr << std::fixed << std::setprecision(4) << "Total score " << scoreSum;
        std::cerr << " Completed Requests " << numCompeleted << std::endl;
    }

    return readResult;
}

GarbageEventOutput Server::garbageEvent() {
    // 获取硬盘数量
    int numDisks = info_.getNumDisks();

    GarbageEventOutput garbageResult;
    std::vector<std::vector<std::pair<int, int>>> swapTable(numDisks, std::vector<std::pair<int, int>>());

    // 优先处理垃圾缓存区
    std::vector<int> movedObjList;
    for (const auto& [objID, repInfo] : garbageBufferMap_) {
        const Object& obj = objectMap_[objID];
        int objTag = obj.getTag();
        int objSize = obj.getSize();
        int diskID = replicaListMap_[objID].front().getDisk();
        if (swapTable[diskID].size() + objSize >= info_.getMaxSwaps()) continue;

        // 写入成功标记
        bool writeSucc = false;
        // 尝试连续写入
        std::vector<int> continousWriteRes = diskList_[diskID].continuousWrite(obj);
        // 若写入成功
        if (!continousWriteRes.empty()) {
            // 成功标记
            writeSucc = true;
            // 确定交换信息并释放缓存存储单元
            // std::cerr << "Frame " << currentFrame_ << " transfer succ: Obj " << objID << " in disk: " << diskID;
            for (int i = 0; i < continousWriteRes.size(); ++i) {
                int writeUnitID = continousWriteRes[i];
                int oldUnitID = replicaListMap_[objID].front().getUnits()[i];
                // std::cerr << "(" << oldUnitID << "->" << writeUnitID << ") ";
                swapTable[diskID].push_back(std::make_pair(writeUnitID, oldUnitID));
                diskList_[diskID].getUnit(oldUnitID).free();
            }
            // std::cerr << ", partFreeUnits: " << diskList_[diskID].getTagPartitionFreeUnits(-2);
            diskList_[diskID].plusFreeUnits(-2, obj.getSize());
            // std::cerr << "->" << diskList_[diskID].getTagPartitionFreeUnits(-2) << std::endl;
            movedObjList.push_back(objID);
            // 创建副本信息
            ReplicaInfo repInfo(diskID, std::move(continousWriteRes));
            // 副本列表索引表
            replicaListMap_[objID].front() = repInfo;
        }
        if (writeSucc) continue;

        // 尝试离散写入
        std::vector<int> discreteWriteRes = diskList_[diskID].discreteWrite(obj);
        // 若写入成功
        if (!discreteWriteRes.empty()) {
            // 成功标记
            writeSucc = true;
            // 确定交换信息并释放缓存存储单元
            // std::cerr << "@Frame " << currentFrame_ << " transfer succ: Obj " << objID << " in disk: " << diskID;
            for (int i = 0; i < discreteWriteRes.size(); ++i) {
                int writeUnitID = discreteWriteRes[i];
                int oldUnitID = replicaListMap_[objID].front().getUnits()[i];
                // std::cerr << "(" << oldUnitID << "->" << writeUnitID << ") ";
                swapTable[diskID].push_back(std::make_pair(writeUnitID, oldUnitID));
                diskList_[diskID].getUnit(oldUnitID).free();
            }
            // std::cerr << ", partFreeUnits: " << diskList_[diskID].getTagPartitionFreeUnits(-2);
            diskList_[diskID].plusFreeUnits(-2, obj.getSize());
            // std::cerr << "->" << diskList_[diskID].getTagPartitionFreeUnits(-2) << std::endl;
            movedObjList.push_back(objID);
            // 创建副本信息
            ReplicaInfo repInfo(diskID, std::move(discreteWriteRes));
            // 副本列表索引表
            replicaListMap_[objID].front() = repInfo;

        }
    }

    // 遍历硬盘
    for (int diskID = 0; diskID < numDisks; ++diskID) {
        // 下一时段
        int nextSeg = currentFrame_ / 1800 + 1;

        // 最后一个时段按本时段内调整
        if (nextSeg == info_.getNumRead()[0].size()) {
            nextSeg--;
        }

        // 确定硬盘在下个时段的标签优先级
        std::vector<int> tags;
        std::vector<int> numTagRead;
        for (const Partition& part : diskList_[diskID].getPartitionList()) {
            if (part.getTag() == -1) continue;
            if (part.getTag() == -2) continue;
            tags.push_back(part.getTag());
            numTagRead.push_back(info_.getNumRead()[part.getTag()][nextSeg]);
        }
        std::vector<int> indices(tags.size());
        for (int i = 0; i < indices.size(); ++i) {
            indices[i] = i;
        }
        sort(indices.begin(), indices.end(), [&numTagRead](int idx1, int idx2) {
            return numTagRead[idx1] > numTagRead[idx2];
        });

        // 优先移动高优先级标签段
        for (int i = 0; i < indices.size(); ++i) {
            // 按序获取标签
            int tag = tags[indices[i]];

            // 获取分区
            const Partition& partInfo = diskList_[diskID].getTagPartition(tag);

            // 从分区末向前遍历
            for (int unitID = partInfo.getEnd() - 1; unitID >= partInfo.getStart(); --unitID) {
                // 跳过空闲存储单元
                if (diskList_[diskID].getUnit(unitID).getStatus() == StorageUnitStatus::FREE) continue;

                // 获取存储对象
                const Object& obj = objectMap_[diskList_[diskID].getUnit(unitID).getObjectID()];
                int objID = obj.getID();
                int objSize = obj.getSize();
                int objTag = obj.getTag();

                // 达到交换次数上限
                if (swapTable[diskID].size() + objSize >= info_.getMaxSwaps()) continue;

                // 写入成功标记
                bool writeSucc = false;
                // // 尝试连续写入
                // std::vector<int> continousWriteRes = diskList_[diskID].continuousWrite(obj);
                // // 若写入成功
                // if (!continousWriteRes.empty()) {
                //     // 成功标记
                //     writeSucc = true;
                //     // 负交换距离取消交换
                //     if (continousWriteRes.back() >= unitID) {
                //         for (int writeUnitID : continousWriteRes) {
                //             diskList_[diskID].getUnit(writeUnitID).free();
                //         }
                //         continue;
                //     }
                //     // 确定交换信息并释放缓存存储单元
                //     // std::cerr << "!Frame " << currentFrame_ << " transfer succ: Obj " << objID << " in disk: " << diskID;
                //     for (int i = 0; i < continousWriteRes.size(); ++i) {
                //         int writeUnitID = continousWriteRes[i];
                //         int oldUnitID = replicaListMap_[objID].front().getUnits()[i];
                //         // std::cerr << "(" << oldUnitID << "->" << writeUnitID << ") ";
                //         swapTable[diskID].push_back(std::make_pair(writeUnitID, oldUnitID));
                //         diskList_[diskID].getUnit(oldUnitID).free();
                //     }
                //     // std::cerr << std::endl;
                //     movedObjList.push_back(objID);
                //     // 创建副本信息
                //     ReplicaInfo repInfo(diskID, std::move(continousWriteRes));
                //     // 副本列表索引表
                //     replicaListMap_[objID].front() = repInfo;
                // }
                // if (writeSucc) continue;
                // 尝试离散写入
                std::vector<int> discreteWriteRes = diskList_[diskID].discreteWrite(obj);
                // 若写入成功
                if (!discreteWriteRes.empty()) {
                    // 成功标记
                    writeSucc = true;
                    // 负交换距离取消交换
                    if (discreteWriteRes.back() >= unitID) {
                        for (int writeUnitID : discreteWriteRes) {
                            diskList_[diskID].getUnit(writeUnitID).free();
                        }
                        continue;
                    }
                    // 确定交换信息并释放缓存存储单元
                    // std::cerr << "!@Frame " << currentFrame_ << " transfer succ: Obj " << objID << " in disk: " << diskID;
                    for (int i = 0; i < discreteWriteRes.size(); ++i) {
                        int writeUnitID = discreteWriteRes[i];
                        int oldUnitID = replicaListMap_[objID].front().getUnits()[i];
                        // std::cerr << "(" << oldUnitID << "->" << writeUnitID << ") ";
                        swapTable[diskID].push_back(std::make_pair(writeUnitID, oldUnitID));
                        diskList_[diskID].getUnit(oldUnitID).free();
                    }
                    // std::cerr << std::endl;
                    movedObjList.push_back(objID);
                    // 创建副本信息
                    ReplicaInfo repInfo(diskID, std::move(discreteWriteRes));
                    // 副本列表索引表
                    replicaListMap_[objID].front() = repInfo;

                }
            }
        }
    }

    garbageResult.setSwapTable(std::move(swapTable));
    // std::cerr << garbageResult;
    return garbageResult;
}

// 初始化tag分区
std::vector<std::vector<Partition>> Server::generatePartitionTable() {
    // 标签数量
    int numTags = info_.getNumTags();

    // 时段数量
    int numSegments = info_.getNumSegments();

    // 每个标签在每个时段上的删除数量表
    const std::vector<std::vector<int>>& deleteTable = info_.getNumDelete();

    // 每个标签在每个时段上的写入数量表
    const std::vector<std::vector<int>>& writeTable = info_.getNumWrite();

    // 每个标签在每个时段上的删除数量前缀和
    std::vector<std::vector<int>> deletePrefixSumTable(numTags, std::vector<int>(numSegments, 0));

    // 每个标签在每个时段上写入数量前缀和
    std::vector<std::vector<int>> writePrefixSumTable(numTags, std::vector<int>(numSegments, 0));

    // 每个标签在每个时段上的存在数量表
    std::vector<std::vector<int>> existTable(numTags, std::vector<int>(numSegments, 0));

    // 每个标签的最大存在数量
    std::vector<int> maxExistList(numTags, 0);

    // 最前列
    for (int tag = 0; tag < numTags; ++tag) {
        deletePrefixSumTable[tag][0] = deleteTable[tag][0];
        writePrefixSumTable[tag][0] = writeTable[tag][0];
        existTable[tag][0] = writeTable[tag][0] - deleteTable[tag][0];
        maxExistList[tag] = existTable[tag][0];
    }

    // 其余列
    for (int seg = 1; seg < numSegments; ++seg) {
        for (int tag = 0; tag < numTags; ++tag) {
            deletePrefixSumTable[tag][seg] = deleteTable[tag][seg] + deletePrefixSumTable[tag][seg - 1];
            writePrefixSumTable[tag][seg] = writeTable[tag][seg] + writePrefixSumTable[tag][seg - 1];
            existTable[tag][seg] = writePrefixSumTable[tag][seg] - deletePrefixSumTable[tag][seg];
            maxExistList[tag] = std::max(maxExistList[tag], existTable[tag][seg]);
        }
    }

    // 每个标签最大存在数量之和
    int maxExistSum = 0;
    for (int tag = 0; tag < numTags; ++tag) {
        maxExistSum += maxExistList[tag];
    }

    // 每个标签最大存在数量占比数量之和
    std::vector<double> maxExistRatio(numTags, 0.0);
    for (int tag = 0; tag < numTags; ++tag) {
        maxExistRatio[tag] = static_cast<double>(maxExistList[tag]) / static_cast<double>(maxExistSum);
    }

    // 单个硬盘大小
    int diskSize = info_.getNumUnitsPerDisk();

    // 单个硬盘有序区占比
    double orderedRatio = 1;

    // 单个硬盘有序区大小
    int orderedSize = orderedRatio * diskSize;

    // 硬盘数量
    int numDisks = info_.getNumDisks();

    // !!!调整项!!!
    // 硬盘所包含标签的表格
    // 一个硬盘内同一个标签可以被包含多次
    // 请确保所有标签都被包含过至少一次
    // 标签存在次序关系
    // 方法一
    // std::vector<std::vector<int>> diskContainTagTable(numDisks);
    // int stride = 10;
    // for (int diskID = 0; diskID < numDisks; ++diskID) {
    //     for (int i = 0; i < stride; ++i) {
    //         int tag = (stride * diskID + i) % info_.getNumTags();
    //         diskContainTagTable[diskID].push_back(tag);
    //     }
    // }

    // 方法二
    // CurveGroup curveGroupSlu;
    // std::vector<std::vector<int>> diskContainTagTable = curveGroupSlu.groupCurves(info_.getReadRatio(), std::vector<int>(10, 10));

    // 方法三
    std::vector<std::vector<int>> diskContainTagTable(numDisks);
    // diskContainTagTable[0] = {4, 8, 0, 6, 9, 13, 14, 10, 15, 12};
    // diskContainTagTable[1] = {4, 8, 0, 5, 6,  9, 10, 13, 14, 15};
    // diskContainTagTable[2] = {4, 8, 0, 6, 5,  9, 10, 13, 14, 15};
    // diskContainTagTable[3] = {4, 8, 0, 1, 5,  9, 10, 13, 12, 15};
    // diskContainTagTable[4] = {4, 3, 1, 0, 2,  5,  7, 11, 10, 15};
    // diskContainTagTable[5] = {4, 3, 1, 0, 2,  5,  7, 11, 10, 15};
    // diskContainTagTable[6] = {4, 3, 1, 2, 0,  5,  9,  7, 11, 12};
    // diskContainTagTable[7] = {8, 3, 1, 6, 2,  7,  9, 11, 12, 14};
    // diskContainTagTable[8] = {8, 3, 1, 2, 6,  7, 11, 12, 13, 14};
    // diskContainTagTable[9] = {8, 3, 1, 2, 6,  7, 12, 13, 14, 11};

    diskContainTagTable[0] = {0, 10, 1, 4, 11, 6, 12, 14, 15, 9};
    diskContainTagTable[1] = {0, 10, 7, 8, 11, 6, 13, 14, 9, 5};
    diskContainTagTable[2] = {0, 10, 7, 8, 11, 6, 13, 14, 9, 5};
    diskContainTagTable[3] = {0, 10, 7, 8, 11, 12, 13, 2, 9, 5};
    diskContainTagTable[4] = {0, 1, 7, 4, 12, 13, 3, 2, 15, 9};
    diskContainTagTable[5] = {0, 1, 7, 4, 12, 13, 3, 2, 15, 9};
    diskContainTagTable[6] = {0, 1, 7, 4, 12, 13, 3, 2, 15, 5};
    diskContainTagTable[7] = {10, 1, 7, 8, 6, 12, 3, 2, 14, 5};
    diskContainTagTable[8] = {10, 1, 4, 8, 11, 6, 3, 2, 14, 15};
    diskContainTagTable[9] = {10, 1, 4, 8, 11, 6, 3, 14, 15, 5};

    // 确定每个标签在所有硬盘里的重复次数（同一个硬盘内重复包含也计入次数）
    std::vector<int> tagRepeatTimes(numTags, 0);
    for (int diskID = 0; diskID < numDisks; ++diskID) {
        for (int tag : diskContainTagTable[diskID]) {
            tagRepeatTimes[tag]++;
        }
    }

    // for (int tag = 0; tag < numTags; ++tag) {
    //     std::cerr << "Tag " << tag << " repeat " << tagRepeatTimes[tag] << std::endl;
    // }

    std::vector<std::vector<Partition>> partitionTable(numDisks);
    for (int diskID = 0; diskID < numDisks; ++diskID) {
        // 已分配空间大小
        int usedSize = 0;

        // 有序区分配
        for (int tag : diskContainTagTable[diskID]) {
            // 可调参数  ******  3.5
            int tagNeedSize = HYPER_HIGHSPEED_AREA_RATIO * info_.getNumUnitsPerDisk() * maxExistRatio[tag] / tagRepeatTimes[tag];

            // 添加分区到分区表
            partitionTable[diskID].push_back(Partition(usedSize, tagNeedSize, tag));

            // 累加已分配大小，以作为下一个分区的起始点
            usedSize += tagNeedSize;
        }

        // 暂存区分配
        int garbageBufferSize = (4 - HYPER_HIGHSPEED_AREA_RATIO) * info_.getNumUnitsPerDisk() / 10;
        partitionTable[diskID].push_back(Partition(usedSize, garbageBufferSize, -2));
        usedSize += garbageBufferSize;

        // 硬盘剩余空间
        int remainSize = diskSize - usedSize;

        // 无序区分配
        partitionTable[diskID].push_back(Partition(usedSize, remainSize, -1));
    }

    return partitionTable;
}

bool Server::isUnitNeedRead(int diskID, int unitID) {
    // 若存储单元空闲，则无需读取
    if (diskList_[diskID].getUnit(unitID).getStatus() == StorageUnitStatus::FREE) return false;

    // 获取存储对象 ID 和对象块 ID
    int objID = diskList_[diskID].getUnit(unitID).getObjectID();
    int blkID = diskList_[diskID].getUnit(unitID).getBlockID();

    // 获取对象请求队列
    std::deque<ReadRequest>& reqDeque = pendingRequestList_.getObjectReadRequestDeque(objID);

    // 若对象请求队列为空，则无需读取
    if (reqDeque.empty()) return false;

    // 若所有请求的该对象块均完成，则无需读取
    if (reqDeque.back().isBitCompleted(blkID)) return false;

    // 需要读取
    return true;
}

// 统计分区剩余区域的每格总分比
std::vector<double> Server::computeAreaScores(int diskID, int headPosition){
    std::vector<double> score(diskList_[diskID].getOrderedSize(), 0.0);
    const std::vector<Partition>& partList = diskList_[diskID].getPartitionList();
    int partID = -1;
    // std::cerr << "AreaScore 1" << std::endl;
    for (int partIdx = 0; partIdx < partList.size() - 2; ++partIdx) {          // 确定分区
        const Partition& part = partList[partIdx];
        if (part.getTag() == -1) continue;
        if (headPosition <= part.getEnd() && headPosition >= part.getStart()){
            partID = partIdx;
            break;
        }
    }
    if(partID == -1) return score;
    const Partition& part = partList[partID];

    double scoreSum = 0;
    // std::cerr << "AreaScore 2 " << part.getEnd() - 1 << "  " << headPosition << " belong to " << part.getTag() << std::endl;
    for (int unitID = part.getEnd() - 1; unitID >= headPosition ; --unitID ) {     // 从后往前检索累加
        if (diskList_[diskID].getUnit(unitID).getStatus() == StorageUnitStatus::FREE) continue;
        int objID = diskList_[diskID].getUnit(unitID).getObjectID();
        int blkID = diskList_[diskID].getUnit(unitID).getBlockID();
        int objSize = objectMap_[objID].getSize();

        std::deque<ReadRequest>& reqDeque = pendingRequestList_.getRequestMap()[objID];
        for (ReadRequest& req : reqDeque) {
            int frameDiff = currentFrame_ - req.getOccurrenceTime();
            // if (req.isBitCompleted(blkID)) continue;
            scoreSum += f[frameDiff] * g[objSize] + h[frameDiff] * g[objSize];
        }
        score[unitID] = scoreSum / (part.getEnd() - unitID);  // 存储这一格的总分比，索引为unitID
    }
    // std::cerr << "AreaScore 3 score = " <<  score[headPosition + 1] << std::endl;
    return score;
}

// 统计一个硬盘中每个Unit的分数
std::vector<double> Server::computeDiskScores(int diskID) {
    std::vector<double> score(diskList_[diskID].getOrderedSize(), 0.0);
    for (int unitID = 0; unitID < score.size(); ++unitID) {
        if (diskList_[diskID].getUnit(unitID).getStatus() == StorageUnitStatus::FREE) continue;
        int objID = diskList_[diskID].getUnit(unitID).getObjectID();
        int blkID = diskList_[diskID].getUnit(unitID).getBlockID();
        int objSize = objectMap_[objID].getSize();
        std::deque<ReadRequest>& reqDeque = pendingRequestList_.getRequestMap()[objID];
        double FutureVersionFac = 0;
        if(currentFrame_ < 84600){
            FutureVersionFac = (double)info_.getNumRead()[objectMap_[objID].getTag()][currentFrame_/1800] / info_.getNumReadSum(currentFrame_/1800);  // 未来视参数，根据当前时段请求预计占比调整跳区策略
        }
        for (ReadRequest& req : reqDeque) {
            int frameDiff = currentFrame_ - req.getOccurrenceTime();
            // if (req.isBitCompleted(blkID)) continue;
            score[unitID] += (f[frameDiff] * g[objSize] + h[frameDiff] * g[objSize] * HYPER_TIMEOUT_COEF) * (1 + FutureVersionFac * HYPER_FUTURE_COEF);   // jyy 修改了h(x)*g(size)   * (1.5)
        }
    }
    return score;
}

void Server::setDiskHeadsArea(int diskID, int headID) {
    // 计算存储单元分数列表
    std::vector<double> score = computeDiskScores(diskID);
    std::vector<double> scorePrefixSum(score.size(), 0.0);
    scorePrefixSum[0] = score[0];
    for (int unitID = 1; unitID < score.size(); ++unitID) {
        scorePrefixSum[unitID] = scorePrefixSum[unitID - 1] + score[unitID];
    }
    
    // 寻找高分区间
    double maxScore = 0;
    int bestStartUnitID = 0;
    int bestEndUnitID = 0;
    bool bestWithCollision = false;
    int collisionHeadID = 0;
    const std::vector<Partition>& partList = diskList_[diskID].getPartitionList();
    for (int partIdx = 0; partIdx < partList.size() - 2; ++partIdx) {
        const Partition& part = partList[partIdx];
        if (part.getTag() == -1) continue;

        // 判断区间磁头冲突
        bool headCollision = false;
        int otherHeadPosition = -6000;
        for (int otherHeadID = 0; otherHeadID < 2; ++otherHeadID) {
            // 跳过自身
            if (otherHeadID == headID) continue;
            otherHeadPosition = diskList_[diskID].getHead(otherHeadID).getUnitID();
            if (otherHeadPosition >= part.getStart() && otherHeadPosition < part.getEnd()) {
                headCollision = true;
                collisionHeadID = otherHeadID;
            }
        }

        // 计算区间得分
        double score = scorePrefixSum[part.getEnd() - 1] - (part.getStart() > 0 ? scorePrefixSum[part.getStart() - 1] : 0);
        score /= part.getSize();

        // 短区间且磁头碰撞，则分数清零
        if (headCollision && part.getEnd() - otherHeadPosition < 99999) {
            score = 0;
        }

        // 更新最高得分
        if (score > maxScore) {
            maxScore = score;
            bestWithCollision = headCollision;
            if (headCollision) {
                bestStartUnitID = otherHeadPosition;
                bestEndUnitID = part.getEnd();
            } else {
                bestStartUnitID = part.getStart();
                bestEndUnitID = part.getEnd();
            }
        }
        
    }

    // 设置磁头任职区间
    // std::cerr << "bestStartUnitID " << bestStartUnitID << " bestEndUnitID " << bestEndUnitID << std::endl;
    if (maxScore < 1e-6) {
        bestStartUnitID = partList[partList.size() - 2].getStart();
        bestEndUnitID = partList.back().getEnd() - 1;
        while (!isUnitNeedRead(diskID, bestStartUnitID)) {
            if (bestStartUnitID > bestEndUnitID) break;
            bestStartUnitID++;
        }
        // std::cerr << "frame " << currentFrame_ << " bestStartUnitID " << bestStartUnitID << " bestEndUnitID " << bestEndUnitID << std::endl;
        if (bestStartUnitID <= bestEndUnitID) {
            diskList_[diskID].getHead(headID).setScanStartUnitID(bestStartUnitID);
            diskList_[diskID].getHead(headID).setScanEndUnitID(bestEndUnitID + 100 <= bestEndUnitID ? bestEndUnitID + 100 : bestEndUnitID);
        }
    } else {
        if (bestWithCollision) {
            int otherHeadPosition = diskList_[diskID].getHead(collisionHeadID).getUnitID();
            // int otherHeadScanStart = diskList_[diskID].getHead(collisionHeadID).getScanStartUnitID();
            // int otherHeadScanEnd = diskList_[diskID].getHead(collisionHeadID).getScanEndUnitID();
            while (!isUnitNeedRead(diskID, bestEndUnitID)) {
                bestEndUnitID--;
            }
            int mid = (otherHeadPosition + bestEndUnitID) / 2;
            diskList_[diskID].getHead(collisionHeadID).setScanStartUnitID(otherHeadPosition);
            diskList_[diskID].getHead(collisionHeadID).setScanEndUnitID(mid);
            diskList_[diskID].getHead(headID).setScanStartUnitID(mid + 1);
            diskList_[diskID].getHead(headID).setScanEndUnitID(bestEndUnitID);
            
            // std::cerr << "Frame " << currentFrame_ << " Disk " << diskID << " Head " << headID << std::endl;
            // std::cerr << "Curr Head " << headID << " start " << diskList_[diskID].getHead(headID).getScanStartUnitID() << " end " << diskList_[diskID].getHead(headID).getScanEndUnitID() << std::endl;
            // std::cerr << "Coll Head " << collisionHeadID << " start " << diskList_[diskID].getHead(collisionHeadID).getScanStartUnitID() << " end " << diskList_[diskID].getHead(collisionHeadID).getScanEndUnitID() << std::endl;
        } else {
            while (!isUnitNeedRead(diskID, bestStartUnitID)) {
                bestStartUnitID++;
            }
            while (!isUnitNeedRead(diskID, bestEndUnitID)) {
                bestEndUnitID--;
            }
            // std::cerr << "frame " << currentFrame_ << " bestStartUnitID " << bestStartUnitID << " bestEndUnitID " << bestEndUnitID << std::endl;
            diskList_[diskID].getHead(headID).setScanStartUnitID(bestStartUnitID);
            diskList_[diskID].getHead(headID).setScanEndUnitID(bestEndUnitID);
        }
    }
}

// void Server::setDiskHeadsArea(int diskID, int headID) {
//     // 计算存储单元分数列表
//     std::vector<double> score = computeDiskScores(diskID);
//     int n = score.size();

//     // 排除其他磁头辖区影响：设置为 -INF，避免被选中
//     for (int otherHeadID = 0; otherHeadID < 2; ++otherHeadID) {
//         if (otherHeadID == headID) continue;
//         int otherHeadUnit = diskList_[diskID].getHead(otherHeadID).getUnitID();
//         int start = diskList_[diskID].getHead(otherHeadID).getScanStartUnitID();
//         int end = diskList_[diskID].getHead(otherHeadID).getScanEndUnitID();
//         if (start >= 0 && end <= n) {
//             for (int i = start; i < end; ++i) {
//                 score[i] = 0;  // 设置一个极小的分数使其被排除
//             }
//         }
//     }

//     // 尝试：将每一个区域长度选为窗口长度
//     // const std::vector<Partition>& partList = diskList_[diskID].getPartitionList();
//     // double maxSum = 0;
//     // int bestStart = 0, bestEnd = 0;
//     // double currentSum = 0.0;
//     // for (int partIdx = 0; partIdx < partList.size() - 1; ++partIdx) {
//     //     const Partition& part = partList[partIdx];
//     //     int windowSize = part.getEnd() - part.getStart();

//     //     for (int i = 0; i < windowSize && i < n; ++i) {     
//     //         currentSum += score[i];
//     //     }
//     //     maxSum = currentSum / windowSize;   // 计算window内平均分
//     //     bestStart = 0;
//     //     bestEnd = windowSize;

//     //     for (int i = windowSize; i < n; ++i) {
//     //         currentSum += score[i] - score[i - windowSize];    // 加上本次分数，减去上区域分数
//     //         if (currentSum / windowSize > maxSum) {
//     //             maxSum = currentSum / windowSize;
//     //             bestStart = i - windowSize + 1;
//     //             bestEnd = i + 1;
//     //         }
//     //     }
//     // }


//     // 滑动窗口寻找最高得分区间
//     const int windowSize = 950; // 可调参数
//     double maxSum = 0;
//     int bestStart = 0, bestEnd = 0;
//     double currentSum = 0.0;

//     for (int i = 0; i < windowSize && i < n; ++i) {
//         currentSum += score[i];
//     }
//     maxSum = currentSum;
//     bestStart = 0;
//     bestEnd = windowSize;

//     for (int i = windowSize; i < n; ++i) {
//         currentSum += score[i] - score[i - windowSize];
//         if (currentSum > maxSum) {
//             maxSum = currentSum;
//             bestStart = i - windowSize + 1;
//             bestEnd = i + 1;
//         }
//     }

//     // 设置磁头任职区间
//     // if(diskID == 0) std::cerr << "best start & end = " << bestStart << " " << bestEnd << std::endl;
//     diskList_[diskID].getHead(headID).setScanStartUnitID(bestStart);
//     diskList_[diskID].getHead(headID).setScanEndUnitID(bestEnd);
// }

 


void Server::initializeActMemo() {
    costToIdxMap_[info_.getTokenLimitPerHead()] = 0;
    costToIdxMap_[1] = 0;
    costToIdxMap_[64] = 1;
    costToIdxMap_[52] = 2;
    costToIdxMap_[42] = 3;
    costToIdxMap_[34] = 4;
    costToIdxMap_[28] = 5;
    costToIdxMap_[23] = 6;
    costToIdxMap_[19] = 7;
    costToIdxMap_[16] = 8;

    std::unordered_map<int, int> idxToCostMap_;
    idxToCostMap_[0] = 1;
    idxToCostMap_[1] = 64;
    idxToCostMap_[2] = 52;
    idxToCostMap_[3] = 42;
    idxToCostMap_[4] = 34;
    idxToCostMap_[5] = 28;
    idxToCostMap_[6] = 23;
    idxToCostMap_[7] = 19;
    idxToCostMap_[8] = 16;

    std::unordered_map<int, int> prevCostIdxToCurrCostIdx;
    prevCostIdxToCurrCostIdx[0] = 1;        // 0 下标表示消耗 1 令牌或 所有 令牌，即前一个动作为非 READ 动作，那么此次 READ 消耗 64 令牌，即下标 1
    prevCostIdxToCurrCostIdx[1] = 2;        // 1 下标（前一次 READ 并消耗 64 令牌）-> 下标 2 （本次 READ 消耗 52 令牌）
    prevCostIdxToCurrCostIdx[2] = 3;        // 2 下标（前一次 READ 并消耗 52 令牌）-> 下标 3 （本次 READ 消耗 42 令牌）
    prevCostIdxToCurrCostIdx[3] = 4;        // 3 下标（前一次 READ 并消耗 42 令牌）-> 下标 4 （本次 READ 消耗 34 令牌）
    prevCostIdxToCurrCostIdx[4] = 5;        // 4 下标（前一次 READ 并消耗 34 令牌）-> 下标 5 （本次 READ 消耗 28 令牌）
    prevCostIdxToCurrCostIdx[5] = 6;        // 5 下标（前一次 READ 并消耗 28 令牌）-> 下标 6 （本次 READ 消耗 23 令牌）
    prevCostIdxToCurrCostIdx[6] = 7;        // 6 下标（前一次 READ 并消耗 23 令牌）-> 下标 7 （本次 READ 消耗 19 令牌）
    prevCostIdxToCurrCostIdx[7] = 8;        // 7 下标（前一次 READ 并消耗 19 令牌）-> 下标 8 （本次 READ 消耗 16 令牌）
    prevCostIdxToCurrCostIdx[8] = 8;        // 8 下标（前一次 READ 并消耗 16 令牌）-> 下标 8 （本次 READ 消耗 16 令牌）


    int numFuture = 20;
    int numSituation = pow(2, numFuture);
    actMemo_ = std::vector<std::vector<char>>(9, std::vector<char>(numSituation, 'p'));

    for (int situation = 0; situation < numSituation; ++situation) {
            
        std::vector<std::vector<std::pair<int, char>>> memo(numFuture, std::vector<std::pair<int, char>>(9, std::make_pair(0, 'p')));
        // 初始化边界：若最后一个未来存储单元需要被读取
        if (situation & (1 << (numFuture - 1))) {
            for (int prevCostIdx = 0; prevCostIdx < 9; ++prevCostIdx) {
                int currCostIdx = prevCostIdxToCurrCostIdx[prevCostIdx];
                int currCost = idxToCostMap_[currCostIdx];
                memo[numFuture - 1][prevCostIdx] = std::make_pair(currCost, 'r');
            }
        }

        // 迭代
        for (int idx = numFuture - 2; idx >= 0; --idx) {
            for (int prevCostIdx = 0; prevCostIdx < 9; ++prevCostIdx) {
                if (situation & (1 << idx)) {
                    // Must Read
                    int currCostIdx = prevCostIdxToCurrCostIdx[prevCostIdx];
                    int currCost = idxToCostMap_[currCostIdx];
                    memo[idx][prevCostIdx] = std::make_pair(currCost + memo[idx + 1][currCostIdx].first, 'r');
                } else {
                    // Read
                    int currCostIdx = prevCostIdxToCurrCostIdx[prevCostIdx];
                    int currCost = idxToCostMap_[currCostIdx];
                    int readTotalCost = currCost + memo[idx + 1][currCostIdx].first;
                    // Pass
                    currCostIdx = 0;
                    currCost = idxToCostMap_[currCostIdx];
                    int passTotalCost = 1 + memo[idx + 1][currCostIdx].first;
                    memo[idx][prevCostIdx] = readTotalCost <= passTotalCost ? std::make_pair(readTotalCost, 'r') : std::make_pair(passTotalCost, 'p');
                }
            }
        }

        for (int prevCostIdx = 0; prevCostIdx < 9; ++prevCostIdx) {
            actMemo_[prevCostIdx][situation] = memo[0][prevCostIdx].second;
        }
    }
}

