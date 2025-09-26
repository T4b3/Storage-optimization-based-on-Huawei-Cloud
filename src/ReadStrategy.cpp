#include "ReadStrategy.hpp"

double evaluate(const Solution& sol, 
    const std::vector<std::vector<double>>& scores, 
    const std::vector<std::vector<int>>& ids, 
    const std::vector<std::pair<std::string, int>>& preActs, 
    int tokenLimit) {

    double total_score = 0;
    std::unordered_set<int> cleared_ids;
    int m = scores.size(), n = scores[0].size();
    std::vector<int> current_tokens(m, 0);          // 每个磁头的当前令牌消耗
    std::vector<std::string> prev_act_types(m);     // 每个磁头的前次操作类型
    std::vector<int> prev_tokens(m);                // 每个磁头的前次操作消耗

    // 初始化前次操作状态
    for (int i = 0; i < m; ++i) {
        prev_act_types[i] = preActs[i].first;
        prev_tokens[i] = preActs[i].second;
    }

    for (int j = 0; j < n; ++j) { // 按列处理所有行
        for (int i = 0; i < m; ++i) {
            char op = sol.actions[i][j];
            int id = ids[i][j];
            int& ct = current_tokens[i];
            std::string& pat = prev_act_types[i];
            int& pt = prev_tokens[i];

            if (op == 'r') {
                if (id == 0) { // 无效操作转为p
                    op = 'p';
                }
                if (cleared_ids.find(id) != cleared_ids.end()) {
                    op = 'p'; // 已被清零无法得分
                }
                if (id != 0) {
                    int cost;
                    if (pat == "r") {
                        cost = std::max(16, static_cast<int>(ceil(0.8 * pt)));
                    } else {
                        if (j == 0 && preActs[i].first == "r") {
                            cost = std::max(16, static_cast<int>(ceil(0.8 * preActs[i].second)));
                        } else {
                            cost = 64;
                        }
                    }
                    if (ct + cost <= tokenLimit) {
                        total_score += scores[i][j];
                        cleared_ids.insert(id);
                        ct += cost;
                        pat = "r";
                        pt = cost;
                    } else {
                        op = 'p'; // 令牌不足转为p
                        ct += 1;
                        pat = "p";
                    }
                }
            } else {
                ct += 1;
                pat = "p";
            }
        }
    }

    // 检查所有磁头的令牌限制
    for (int i = 0; i < m; ++i) {
        if (current_tokens[i] > tokenLimit) return -std::numeric_limits<double>::infinity();
    }
    return total_score;
}

Solution greedy_initial(const std::vector<std::vector<double>>& scores, 
    const std::vector<std::vector<int>>& ids, 
    const std::vector<std::pair<std::string, int>>& preActs, 
    int tokenLimit) {

    int m = scores.size(), n = scores[0].size();
    Solution sol;
    sol.actions.resize(m);

    for (int i = 0; i < m; ++i) {
        sol.actions[i].resize(n);
        int current_token = 0;
        std::string prev_act_type = preActs[i].first;
        int prev_token = preActs[i].second;

        for (int j = 0; j < n; ++j) {
            int id = ids[i][j];
            if (id == 0) {
                sol.actions[i][j] = 'p';
                current_token += 1;
                prev_act_type = "p";
                continue;
            }

            // 计算r操作成本
            int cost;
            if (prev_act_type == "r") {
                cost = std::max(16, static_cast<int>(ceil(0.8 * prev_token)));
            } else {
                if (preActs[i].first == "r" && j == 0) {
                    cost = std::max(16, static_cast<int>(ceil(0.8 * preActs[i].second)));
                } else {
                    cost = 64;
                }
            }

            if (current_token + cost <= tokenLimit) {
                sol.actions[i][j] = 'r';
                current_token += cost;
                prev_act_type = "r";
                prev_token = cost;
            } else {
                sol.actions[i][j] = 'p';
                current_token += 1;
                prev_act_type = "p";
            }
        }
    }
    sol.score = evaluate(sol, scores, ids, preActs, tokenLimit);
    return sol;
}

Solution simulated_annealing(const std::vector<std::vector<double>>& scores, 
    const std::vector<std::vector<int>>& ids, 
    const std::vector<std::pair<std::string, int>>& preActs, 
    int tokenLimit) {

    int m = scores.size(), n = scores[0].size();
    Solution current = greedy_initial(scores, ids, preActs, tokenLimit);
    Solution best = current;

    std::default_random_engine generator;
    std::uniform_int_distribution<int> row_dist(0, m-1);
    std::uniform_int_distribution<int> col_dist(0, n-1);

    double T = 100.0;              // 初始温度
    double cooling_rate = 0.85;    // 冷却率
    int iterations = 0;         // 迭代次数

    for (int iter = 0; iter < iterations; ++iter) {
        Solution neighbor = current;
        // 随机选择修改位置
        int i = row_dist(generator);
        int j = col_dist(generator);

        // 尝试反转操作
        if (neighbor.actions[i][j] == 'p' && ids[i][j] != 0) {
        neighbor.actions[i][j] = 'r';
        } else {
        neighbor.actions[i][j] = 'p';
        }

        // 评估新解
        double current_score = current.score;
        double neighbor_score = evaluate(neighbor, scores, ids, preActs, tokenLimit);

        // 接受准则
        if (neighbor_score > current_score || 
            (neighbor_score > -std::numeric_limits<double>::infinity() && 
            current_score > -std::numeric_limits<double>::infinity() && 
            exp((neighbor_score - current_score)/T) > (double)rand()/RAND_MAX)) {
                current = neighbor;
                current.score = neighbor_score;
                if (current.score > best.score) best = current;
        }
        T *= cooling_rate;
    }
    return best;
}