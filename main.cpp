#include <iostream>
#include <string>
#include "GlobalPreprocessInfo.hpp"
#include "Server.hpp"
#include "DeleteEventInput.hpp"
#include "DeleteEventOutput.hpp"
#include "WriteEventInput.hpp"
#include "WriteEventOutput.hpp"
#include "ReadEventInput.hpp"


int main() {

    // 全局预处理阶段
    GlobalPreprocessInfo globalPreprocInfo;
    std::cin >> globalPreprocInfo;
    int numFrames = globalPreprocInfo.getNumFrames() + 105;
    Server server(std::move(globalPreprocInfo));
    std::cout << "OK" << std::endl;
    std::cout.flush();

    // 交互阶段numFrames
    for (int frame = 1; frame <= numFrames; ++frame) {
        // 时间片对齐事件
        std::string head;
        int currentFrame;
        std::cin >> head >> currentFrame;
        if (frame != currentFrame) return -1;
        server.frameInitialize(frame);
        std::cout << head << ' ' << frame << std::endl;
        std::cout.flush();

        // 对象删除事件
        DeleteEventInput deleteInput;
        std::cin >> deleteInput;
        std::cout << server.deleteEvent(deleteInput);
        std::cout.flush();
        // if (currentFrame >= 25400) {
        //     std::cerr << "Frame " << currentFrame << " delete event succ." << std::endl;
        // }

        // 对象写入事件
        WriteEventInput writeInput;
        std::cin >> writeInput;
        std::cout << server.writeEvent(writeInput);
        std::cout.flush();
        // if (currentFrame >= 25400) {
        //     std::cerr << "Frame " << currentFrame << " write event succ." << std::endl;
        // }

        // 对象读取事件
        ReadEventInput readInput;
        std::cin >> readInput;
        std::cout << server.readEvent(readInput, currentFrame);
        std::cout.flush();
        // if (currentFrame >= 25400) {
        //     std::cerr << "Frame " << currentFrame << " read event succ." << std::endl;
        // }

        // 垃圾回收事件
        if (currentFrame % 1800 == 0) {
            std::string garbageHead1;
            std::string garbageHead2;
            std::cin >> garbageHead1 >> garbageHead2;
            std::cout << server.garbageEvent();
            std::cout.flush();
            // std::cerr << "Frame " << currentFrame << " garbage event succ." << std::endl;
        }

    }

    return 0;
}