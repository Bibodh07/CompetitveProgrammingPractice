#include <stack>
#include <vector>
#include <iostream>
#include <cctype>
#include <utility>
#include <cmath>
#include <unordered_set>
#include <algorithm>
#include <list>
#include <unordered_map>
#include <iterator>

std::string decodeString(std::string s) 
{

    int repeatedNum = 0;
    std::string current = "";
    std::stack<std::pair<std::string, int>> st;

    for(int i=0; i<s.length(); i++)
    {
        if(std::isdigit(static_cast<unsigned char>(s[i])))
        {
            repeatedNum = s[i] - '0';
        }

        else if(s[i] == '[')
        {
            st.push({current, repeatedNum});
            repeatedNum = 0;
            current = "";
        }

        else if (s[i] == ']')
        {
            int rep = st.top().second;
            std::string suff = st.top().first;
            std::string final = "";

            for(int i=0; i<rep; i++)
            {
                final += current;
            }

            current = suff + final;
            st.pop();

        }

        else{
            current += s[i];
        }
    }

    return current;

}



std::vector<int> asteroidCollision(std::vector<int>& asteroids)
{

    std::stack<int> st;
    st.push(asteroids.back());
    std::vector<int> result;
    bool survives = true;
    for(int i = (int)asteroids.size()-2; i >= 0; i--)
    {
        while(!st.empty() && asteroids[i] > 0 && st.top() < 0 && survives )
        {
            if(std::abs(st.top()) == std::abs(asteroids[i]))
            {
                survives = false;
                st.pop();
            }
            else if(std::abs(asteroids[i]) < std::abs(st.top()) )
            {
                survives = false;
            }
            else{
                st.pop();
            }
        }

        if(survives){
            st.push(asteroids[i]);
        }
        else{
            survives = true;
        }
    }

    while(!st.empty())
    {
        result.push_back(st.top());
        st.pop();
    }

    return result;
    
}



struct ListNode
{
    int value;
    ListNode* next;
};


ListNode* middleNode(ListNode* head)
{

    if (head == nullptr || head->next == nullptr)
    return;


    ListNode* fastPointer = head;
    ListNode* slowPointer = head;

    while(fastPointer != nullptr && fastPointer->next != nullptr)
    {
        fastPointer = fastPointer->next->next;
        slowPointer = slowPointer->next;
    }

    return slowPointer;
}

ListNode* reverseLinkedList(ListNode* head)
{

    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }
    ListNode* pointer_A = head;
    ListNode* pointer_B = head->next;
    ListNode* temp = pointer_B->next;
    pointer_B->next = pointer_A;
    pointer_A->next = nullptr;

    pointer_A = pointer_B;
    pointer_B = temp;

    while(pointer_B != nullptr)
    {
        ListNode* temp = pointer_B->next;
        pointer_B->next = pointer_A;
        pointer_A = pointer_B;
        pointer_B = temp;    
    }

    return pointer_A;

}

void reorderList(ListNode* head)
{


    ListNode* middle = middleNode(head);
    ListNode* subhead = middle;
    middle = middle->next;
    subhead->next = nullptr;

    ListNode* newList = reverseLinkedList(middle);
    ListNode* curr = head;

    while(newList != nullptr)
    {
        ListNode* temp = curr->next;
        ListNode* subtemp = newList->next;

        curr->next = newList;
        newList->next = temp;
        curr = temp;
        newList = subtemp;
    }

}


int longestConsecutive(std::vector<int>& nums) 
{
    int result = 0;
    std::unordered_set<int> s;

    for(int i=0; i<(int)nums.size(); i++)
    {
        s.insert(nums[i]);
    }

    for(int n : s)
    {
        auto it = s.find(n-1);
        if(it == s.end())
        {
            int x = n;
            int sequence = 0;
            auto it = s.find(x);
            while(it != s.end())
            {
                sequence += 1;
                x+=1;
                it = s.find(x);               
            }
              
            result = std::max(result, sequence);
        }

    }

    return result;
}


int lengthOfLongestSubstring(std::string s)
{
    std::unordered_set<char> st;
    int l = 0;
    int result = 0;

    for(int r = 0; r < s.length(); r++)
    {


        while(st.find(s[r]) != st.end())
        {
            st.erase(s[l]);
            l++;
        }

        st.insert(s[r]);

        result = std::max(result, r-l+1);

    }

    return result;
    
}


class LRUCache {

    private:
        std::list<std::pair<int, int>> cache;
        std::unordered_map<int, std::list<std::pair<int, int>>::iterator> mp;
        int capacity;


public:
    LRUCache(int capacity):
        capacity(capacity)
    {

    }

    

    int get(int key)
    {
        auto it = mp.find(key);
        if(it != mp.end())
        {
            cache.splice(cache.end(), cache, it->second);
            return it->second->second;
        }

        else{
            return -1;
        }
    }

    void put(int key, int value)
    {

        auto it = mp.find(key);

        if(it != mp.end())
        {
            it->second->second = value;
            cache.splice(cache.end(), cache, it->second);           
        }
        else{
            cache.push_back({key, value});
            auto it = std::prev(cache.end());
            mp[key] = it;
        }


        if((int)cache.size() > capacity)
        {
            auto it = cache.begin();
            int del_key = it->first;
            mp.erase(del_key);
            cache.pop_front();
            
        }

    }
};



int maximumSubarray(std::vector<int> nums)
{
    int best_maximum = nums[0]; 
    int current_best = nums[0]; 

    for(int i = 1; i< (int)nums.size(); i++)
    {
        current_best += nums[i];

        if(current_best < nums[i])
        {
             current_best = nums[i];

        }

        best_maximum = std::max(best_maximum, current_best);



    }

            return best_maximum;
}



int characterReplacement(std::string s, int k) {

    std::unordered_map<char, int> mp;
    int l = 0;
    int result = 0;

    for(int r = 0; r<s.length(); r++)
    {
        mp[s[r]] += 1;
        int window_length = r-l+1;
        auto it = std::max_element(
            mp.begin(), mp.end(),
            [](const auto &a, const auto &b){
                    return a.second < b.second;
            }
        );

        int highest_frequency = it->second;

        while(window_length - highest_frequency > k)
        {
            mp[s[l]] -= 1;
            if(mp[s[l]] == 0)
            {
                mp.erase(s[l]);
            }
            l++;

            if(mp.empty())
            {
                break;
            }

            it = std::max_element(
            mp.begin(), mp.end(),
            [](const auto &a, const auto &b){
                    return a.second < b.second;
            }
            );
            window_length = r - l +1; 
            highest_frequency = it->second;

        }

        result = std::max(result, (r-l+1));
    }
    return result;
}