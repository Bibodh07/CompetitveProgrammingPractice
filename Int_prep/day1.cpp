#include <utility>
#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <unordered_map>
#include <queue>
std::vector<std::vector<int>> threeSum(std::vector<int> nums)
{
    std::vector<std::vector<int>> result;
    int len = (int)nums.size();

    std::sort(nums.begin(), nums.end());

    for (int i = 0; i < len - 2; i++)
    {
        // Skip duplicate fixed elements
        if (i > 0 && nums[i] == nums[i - 1])
            continue;

        int l = i + 1;
        int r = len - 1;

        while (l < r)
        {
            int sum = nums[i] + nums[l] + nums[r];

            if (sum > 0)
            {
                r--;
            }
            else if (sum < 0)
            {
                l++;
            }
            else
            {
                result.push_back({nums[i], nums[l], nums[r]});

                l++;
                r--;

                // Skip duplicate left values
                while (l < r && nums[l] == nums[l - 1])
                    l++;

                // Skip duplicate right values
                while (l < r && nums[r] == nums[r + 1])
                    r--;
            }
        }
    }

    return result;
}



int waterContainer(std::vector<int> heights)
{

    int l = 0;
    int r = (int)heights.size() - 1;

    int maxHeight= std::min(heights[r], heights[l]) * (r-l);

    while (l < r)
    {

        if(heights[l] <= heights[r])
        {
            l+=1;
            int curr_height = std::min(heights[r], heights[l]) * (r-l);
            maxHeight = std::max(maxHeight, curr_height);
        }
        else{
            r-=1;
            int curr_height = std::min(heights[r], heights[l]) * (r-l);
            maxHeight = std::max(maxHeight, curr_height);
        }

    }

    return maxHeight;
}


bool containsDuplicate(std::vector<int> arr)
{
    std::unordered_set<int> track;

    for(int i = 0; i<(int)arr.size(); i++)
    {
        if(track.count(arr[i]) >= 1)
        {
            return true;
        }

        track.insert(arr[i]);
    }

    return false;
}


bool isAnagram(std::string s, std::string t)
{


    if(s.length() != t.length())
    {
        return false;
    }
    std::unordered_map<char, int> mp;

    for(int i = 0; i < (int)s.length(); i++)
    {
        mp[s[i]] += 1;
    }

    for(int j = 0; j< (int)t.length(); j++)
    {
        auto it = mp.find(t[j]);
        if(it == mp.end()){
            return false;
        }
        else{
            mp[t[j]] -=1;
        }

    }

    for(const auto& [K, V] : mp)
    {
        if(V != 0)
        {
            return false;
        }
    }


    return true;

}


struct CompareSecond {
    bool operator()(const std::pair<int, int>& a, const std::pair<int, int>& b) {
        return a.second < b.second; // Use '<' for a max-heap
    }
};

std::vector<std::pair<int, int>> topKfreq(std::vector<int> arr, int k)
{
    std::vector<std::pair<int, int>> result; 
    std::unordered_map<int, int> mp;
    std::priority_queue<std::pair<int,int>, std::vector<std::pair<int, int>>, CompareSecond> hp;

    for (int i = 0; i<(int)arr.size(); i++)
    {
        mp[arr[i]]++;
    }

    for(const auto& [K, V]: mp){
        hp.push({K, V});
    }

    for (int i =0; i<k; i++)
    {
        result.push_back(hp.top());
        hp.pop();
    }



    return result;

}



std::vector<std::vector<std::string>> grpAnagram(std::vector<std::string> arr)
{
    std::vector<std::vector<std::string>> result;
    std::unordered_map<std::string, std::vector<std::string>> mp;

    for(int i = 0; i < (int)arr.size(); i++)
    {
        std::string cp = arr[i];
        std::sort(cp.begin(), cp.end());
        
        mp[cp].push_back(arr[i]);
    }

    for(const auto&[K, V]: mp){
        result.push_back(V);
    }

    return result;
}


int longestSequence(std::vector<int> arr)
{
    std::unordered_set<int> st;

    for(int i = 0; i < (int)arr.size(); i++)
    {
        st.insert(arr[i]);
    }

    int bestSequence = 0;

    for(int i = 0; i < (int)arr.size(); i++)
    {
        if(st.find(arr[i] - 1) == st.end())
        {
            int next = arr[i] + 1;
            int currSequence = 1;

            while(st.find(next) != st.end())
            {
                currSequence += 1;
                next += 1;
            }

            bestSequence = std::max(currSequence, bestSequence);
        }
    }

    return bestSequence;
}


