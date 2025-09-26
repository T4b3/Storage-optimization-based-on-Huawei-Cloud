#include "read_stategy.hpp"

int cal_stategy_rr_cost(int prev_cost, int blank_length, int object_length){
    int stategy_rr_cost = 0;
    int total_length = blank_length + object_length;
    int temp_value_64[7] = {0, 0, 94, 128, 156, 179, 198};
    int temp_value_52[6] = {0, 0, 76, 104, 127, 146};
    int temp_value_42[6] = {0, 0, 62, 85, 104};
    int temp_value_34[6] = {0, 0, 51, 70};
    int temp_value_28[6] = {0, 0, 42};
    switch (prev_cost)
    {
    case 64:
        if ( total_length <= 6){
            stategy_rr_cost = temp_value_64[total_length];
        }
        else {
            stategy_rr_cost = temp_value_64[6] + 16 * (total_length - 6);
        }
        break;

    case 52:
        if ( total_length <= 5){
            stategy_rr_cost = temp_value_52[total_length];
        }
        else {
            stategy_rr_cost = temp_value_52[5] + 16 * (total_length - 5);
        }
        break;

    case 42:
        if ( total_length <= 4){
            stategy_rr_cost = temp_value_42[total_length];
        }
        else {
            stategy_rr_cost = temp_value_42[4] + 16 * (total_length - 4);
        }
        break;

    case 34:
        if ( total_length <= 3){
            stategy_rr_cost = temp_value_34[total_length];
        }
        else {
            stategy_rr_cost = temp_value_34[3] + 16 * (total_length - 3);
        }
        break;

    case 28:
        if ( total_length <= 2){
            stategy_rr_cost = temp_value_28[total_length];
        }
        else {
            stategy_rr_cost = temp_value_28[2] + 16 * (total_length - 2);
        }
        break;
        
    case 23:
        stategy_rr_cost = 19 + 16 * (total_length - 1);
        break;

    case 19:
    case 16:
        stategy_rr_cost = 16 * total_length;
        break;
    
    default:
        // printf("Error : Wrong previous cost!");
        return -1;
        break;
    }

    return stategy_rr_cost;
}

/// @brief 计算两策略消耗并比较 (n=0直接read)
/// @param prev_cost 上一位读消耗，为1返回pr，其余值取64,52,42,34,28,19,16
/// @param blank_length 空白长度，n >= 1
/// @param object_length 对象长度，x >= 0
/// @return 返回0为策略pr，1为策略rr
int read_stategy11(int prev_cost, int blank_length, int object_length){
    if (object_length == 0) return 0;

    // 策略pr
    int temp_value_pr[6] = {0, 64, 116, 158, 192, 220}; 
    int stategy_pr_cost = blank_length + temp_value_pr[object_length];
    // printf("if pass -> read, will cost %d token ~~~ \n", stategy_pr_cost);

    // 策略rr
    int stategy_rr_cost = cal_stategy_rr_cost(prev_cost, blank_length, object_length);
    if (stategy_rr_cost == -1) return 0;
    // printf("if read -> read, will cost %d token ~~~ \n", stategy_rr_cost);

    if ( stategy_pr_cost > stategy_rr_cost){
        return 1;
    }
    return 0;
}
