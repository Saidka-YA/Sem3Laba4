#include "../headers/Banker.h"

bool IsSafeState(const std::vector<int>& available, const std::vector<std::vector<int>>& allocation,
                 const std::vector<std::vector<int>>& maximum, std::vector<int>& order)
{
    order.clear();
    if (allocation.size() != maximum.size())
        return false;
    std::vector<int> work = available;
    std::vector<bool> finished(allocation.size(), false);
    for (size_t i = 0; i < allocation.size(); i++)
        if (allocation[i].size() != work.size() || maximum[i].size() != work.size())
            return false;
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (size_t i = 0; i < allocation.size(); i++)
        {
            if (finished[i])
                continue;
            bool canFinish = true;
            for (size_t j = 0; j < work.size(); j++)
                if (maximum[i][j] < allocation[i][j] || maximum[i][j] - allocation[i][j] > work[j])
                    canFinish = false;
            if (!canFinish)
                continue;
            for (size_t j = 0; j < work.size(); j++)
                work[j] += allocation[i][j];
            finished[i] = true;
            order.push_back(static_cast<int>(i));
            changed = true;
        }
    }
    return order.size() == allocation.size();
}
