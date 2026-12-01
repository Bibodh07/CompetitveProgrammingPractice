#include <queue>
#include <unordered_map>
#include <vector>
#include <functional>


std::vector<int> topKelements(std::vector<int>& nums, int k)
{
    std::unordered_map<int, int> tracker;

    for(int i = 0; i < (int)nums.size(); i++)
    {
        tracker[nums[i]] += 1;
    }

    std::vector<int> result; 
    std::priority_queue<
        std::pair<int,int>,
        std::vector<std::pair<int,int>>,
        std::greater<std::pair<int,int>>
    > minHeap;

    for (auto& [num, freq] : tracker)
        {
            std::pair<int,int> p1 = {freq, num};

            if(minHeap.size() < k){
                minHeap.push(p1);
            }
            else{

                std::pair<int, int> current_val = minHeap.top();
                if(current_val.first < p1.first){
                minHeap.pop();
                minHeap.push(p1);
                }
            }
        }

        while(minHeap.size() > 0)
        {
            std::pair<int, int> answer = minHeap.top();
            result.push_back(answer.second);
            minHeap.pop();
        }

        return result;
}