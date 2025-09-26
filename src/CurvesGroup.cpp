#include "CurvesGroup.hpp"

double CurveGroup::calculateSmoothness(const std::vector<int>& group, const std::vector<std::vector<double>>& curves) {
    int numPoints = curves[0].size(); // 假设所有曲线长度相同
    std::vector<double> combinedWaveform(numPoints, 0.0);

    // 叠加波形
    for (int curveId : group) {
        for (int i = 0; i < numPoints; ++i) {
            combinedWaveform[i] += curves[curveId][i];
        }
    }

    // 计算平滑性（二阶差分平方和）
    double smoothness = 0.0;
    for (int i = 1; i < numPoints - 1; ++i) {
        double secondDerivative = combinedWaveform[i - 1] - 2 * combinedWaveform[i] + combinedWaveform[i + 1];
        smoothness += secondDerivative * secondDerivative;
    }
    return smoothness;
}

void CurveGroup::ensureAllCurvesIncludedAndBalanced(std::vector<std::vector<int>>& groups, const std::vector<std::vector<double>>& curves, int numCurves) {
    std::vector<int> usageCount(numCurves, 0);
    for (const auto& group : groups) {
        for (int curveId : group) {
            usageCount[curveId]++;
        }
    }

    // 找出未被使用的或使用次数最少的曲线
    std::vector<std::pair<int, int>> sortedCurves; // pair<curveId, usageCount>
    for (int i = 0; i < numCurves; ++i) {
        sortedCurves.emplace_back(i, usageCount[i]);
    }
    sort(sortedCurves.begin(), sortedCurves.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        return a.second < b.second;
    });

    // 将较少使用的曲线分配到最优组中
    std::random_device rd;
    std::mt19937 rng(rd());

    for (const auto& p : sortedCurves) { // 使用传统的迭代方式
        int curveId = p.first;
        if (usageCount[curveId] == 0) { // 如果曲线尚未被使用
            int bestGroup = -1;
            double bestScore = std::numeric_limits<double>::infinity();

            // 找到最优的组添加该曲线
            for (size_t g = 0; g < groups.size(); ++g) {
                if (find(groups[g].begin(), groups[g].end(), curveId) == groups[g].end()) { // 确保不重复
                    std::vector<int> tempGroup = groups[g];
                    tempGroup.push_back(curveId);
                    double score = calculateSmoothness(tempGroup, curves);

                    if (score < bestScore) {
                        bestScore = score;
                        bestGroup = g;
                    }
                }
            }

            // 添加曲线到最优组
            if (bestGroup != -1) {
                groups[bestGroup].push_back(curveId);
                usageCount[curveId]++;
            }
        }
    }
}

std::vector<std::vector<int>> CurveGroup::groupCurves(const std::vector<std::vector<double>>& curves, const std::vector<int>& groupSizes) {
    int numGroups = groupSizes.size();
    int numCurves = curves.size();

    // 初始化分组
    std::vector<std::vector<int>> groups(numGroups);
    std::vector<int> usageCount(numCurves, 0); // 记录每条曲线的使用次数

    // 强制分组
    for (int g = 0; g < numGroups; ++g) {
        int targetSize = groupSizes[g];

        while ((int)groups[g].size() < targetSize) {
            int bestCurve = -1;
            double bestScore = std::numeric_limits<double>::infinity();

            // 遍历所有曲线，寻找最优添加曲线
            for (int curveId = 0; curveId < numCurves; ++curveId) {
                if (find(groups[g].begin(), groups[g].end(), curveId) == groups[g].end()) { // 确保不重复
                    std::vector<int> tempGroup = groups[g];
                    tempGroup.push_back(curveId);
                    double score = calculateSmoothness(tempGroup, curves);

                    // 考虑均衡性，给较少使用的曲线加分
                    score += static_cast<double>(usageCount[curveId]) * 0.1;

                    if (score < bestScore) {
                        bestScore = score;
                        bestCurve = curveId;
                    }
                }
            }

            // 添加最优曲线到当前组
            if (bestCurve != -1) {
                groups[g].push_back(bestCurve);
                usageCount[bestCurve]++;
            } else {
                std::cerr << "Error: Unable to satisfy group size constraints." << std::endl;
                return groups;
            }
        }
    }

    // 确保每条曲线至少被包含一次且均衡使用
    ensureAllCurvesIncludedAndBalanced(groups, curves, numCurves);

    return groups;
}