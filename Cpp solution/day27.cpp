#include <unordered_map>
#include <vector>

int subarraySum(std::vector<int>& nums, int k)
{
    int result = 0;
    std::unordered_map<int, int> table;
    table[0] = 1;

    int sum = 0;
    for(int i=1; i <(int) (nums.size()+1); i++)
    {

        sum += nums[i-1];

        if(table.count(sum - k) > 0)
        {
            result += table[sum-k];
        }

        table[sum] += 1;


    }

    return result;


}