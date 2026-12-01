#pragma once
#include <vector>

bool IsSafeState(const std::vector<int>& available, const std::vector<std::vector<int>>& allocation,
                 const std::vector<std::vector<int>>& maximum, std::vector<int>& order);
