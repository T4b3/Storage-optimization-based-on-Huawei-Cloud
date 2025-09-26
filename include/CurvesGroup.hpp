#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
#include <numeric>
#include <limits>

class CurveGroup {
private:

    /// @brief 计算叠加波形的平滑性（目标函数）
    /// @param group 分组的曲线下标表
    /// @param curves 曲线列表
    /// @return 平滑性（二阶差分平方和）
    double calculateSmoothness(const std::vector<int>& group, const std::vector<std::vector<double>>& curves);

    /// @brief 确保每条曲线至少被包含一次且均衡使用
    /// @param groups 分组的曲线下标表
    /// @param curves 曲线列表
    /// @param numCurves 曲线数量
    void ensureAllCurvesIncludedAndBalanced(std::vector<std::vector<int>>& groups, const std::vector<std::vector<double>>& curves, int numCurves);

public:
    /// @brief 分组曲线，确保每一组内曲线的叠加波形没有明显波谷，且尽可能保持平滑的高值
    /// @param curves 曲线列表
    /// @param groupSizes 每个组的曲线数量
    /// @return 分组的曲线下标表
    std::vector<std::vector<int>> groupCurves(const std::vector<std::vector<double>>& curves, const std::vector<int>& groupSizes);

};

