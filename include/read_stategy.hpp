#pragma once

#include <iostream>

int cal_stategy_rr_cost(int prev_cost, int blank_length, int object_length);

/// @brief 计算两策略消耗并比较 (n=0直接read)
/// @param prev_cost 上一位读消耗，为1返回pr，其余值取64,52,42,34,28,19,16
/// @param blank_length 空白长度，n >= 1
/// @param object_length 对象长度，x >= 1
/// @return 返回0为策略pr，1为策略rr

int read_stategy11(int prev_cost, int blank_length, int object_length);
