#pragma once

#include <vector>
#include <string>
#include <unordered_set>
#include <cmath>
#include <random>
#include <algorithm>
#include <limits>

struct Solution {
    std::vector<std::string> actions; // 每行的操作序列
    double score;
};

/// @brief 评估函数，计算总得分并检查可行性
/// @param sol 解
/// @param scores 分数表
/// @param ids ID 表
/// @param preActs 磁头前动作
/// @param tokenLimit 令牌限制
/// @return 得分
double evaluate(const Solution& sol, 
    const std::vector<std::vector<double>>& scores, 
    const std::vector<std::vector<int>>& ids, 
    const std::vector<std::pair<std::string, int>>& preActs, 
    int tokenLimit);

/// @brief 贪心初始解生成
/// @param scores 分数表
/// @param ids ID 表
/// @param preActs 磁头前动作
/// @param tokenLimit 令牌限制
/// @return 解
Solution greedy_initial(const std::vector<std::vector<double>>& scores, 
    const std::vector<std::vector<int>>& ids, 
    const std::vector<std::pair<std::string, int>>& preActs, 
    int tokenLimit);

/// @brief 模拟退火算法
/// @param scores 分数表
/// @param ids ID 表
/// @param preActs 磁头前动作
/// @param tokenLimit 令牌限制
/// @return 解
Solution simulated_annealing(const std::vector<std::vector<double>>& scores, 
    const std::vector<std::vector<int>>& ids, 
    const std::vector<std::pair<std::string, int>>& preActs, 
    int tokenLimit);
