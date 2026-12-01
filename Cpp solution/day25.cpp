
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

bool containsDuplicate(std::vector<int>& arr)
{
    std::unordered_map<int, int> tracker; 

    for(int i = 0; i < (int)arr.size(); i++)
    {
        if(tracker[arr[i]] >= 1)
        {
            return true;
        }

        tracker[arr[i]] += 1;

    }
    return false;
}


std::vector<int> twoSum(std::vector<int>& nums, int target)
{

    std::unordered_map<int, int> tracker; 


    for(int i =0; i < (int)nums.size(); i++ )
    {
        int need = target - nums[i];
        if(tracker.count(need) >= 1) 
        {
            return {tracker[need], i};
        }

        tracker[nums[i]] = i;
    }

    return {-1, -1};

}

bool isAnagram(std::string s, std::string t)
{

        if(s.length() != t.length())
        {
            return false;
        }


        std::unordered_map<char, int> tracker; 

        for(int i = 0; i < s.length(); i++)
        {
            tracker[s[i]] += 1;
        }

        for(int i = 0; i < t.length(); i++)
        {

            tracker[t[i]] -= 1;

        }

        for (int i = 0; i < s.length(); i++)
        {

            if(tracker[s[i]] != 0)
            {
                return false;
            }

        }

        return true;


}


std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string>& strs)
{

    std::unordered_map<std::string, std::vector<std::string>> tracker; 
    std::vector<std::string> copy(strs.size(), "");

    for (int w = 0; w < strs.size(); w++)
    {
        copy[w] = strs[w];
        std::sort(copy[w].begin(), copy[w].end());
    }

    for( int x = 0; x < (int)strs.size(); x++)
    {
        tracker[copy[x]].push_back(strs[x]);
    }



    std::vector<std::vector<std::string>> result;

    for (auto& entry : tracker)
    {
        result.push_back(entry.second);
    }

    return result;

    

}