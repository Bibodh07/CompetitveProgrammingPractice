#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <iostream>
#include <list>
#include <iterator>
#include <utility>
#include <limits>
#include <algorithm>
#include <stack>
#include <cctype>


int subArrayCount(std::vector<int> arr, int target)
{
    std::unordered_map<int, int> mp;
    mp[0] = 1;

    int sum = 0;
    int result = 0;

    for(int i = 0; i < (int)arr.size(); i++)
    {
        sum += arr[i];

        auto it = mp.find(sum - target);

        if(it != mp.end())
        {
            result += it->second;
        }

        mp[sum] += 1;
    }

    return result;
}



int lengthOfLongestSubstring(std::string s)
{
    std::unordered_set<char> st;

    int left = 0;
    int best = 0;

    for(int right = 0; right < (int)s.length(); right++)
    {
        while(st.find(s[right]) != st.end())
        {
            st.erase(s[left]);
            left++;
        }

        st.insert(s[right]);

        best = std::max(best, right - left + 1);
    }

    return best;
}


class LRUCache
{

    private:
        int capacity;

        std::list<std::pair<int, int>> cache;

        std::unordered_map<int, std::list<std::pair<int, int>>::iterator> mp;

    public:
        LRUCache (int capacity):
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

            return -1;    
        }

        void put(int key, int value)
        {
            auto m_it = mp.find(key);
            if(m_it == mp.end()){
                cache.push_back({key,value});
                auto it = std::prev(cache.end());
                mp[key] = it;
            }
            else{
                m_it->second->second = value;
                cache.splice(cache.end(), cache, m_it->second);
            }

            if(cache.size() > capacity)
            {
                auto r_it = cache.begin();
                mp.erase(r_it->first);
                cache.pop_front();
            }
        }




};



class s_Stack
{
    private:

        std::list<std::pair<int, int>> stack;
    public:
        s_Stack()
        {

        }

        void push(int val)
        {
            if (stack.size() > 0){
                int min_val = std::min(stack.front().second, val);
                stack.push_front({val, min_val});
            }
            else{
                stack.push_front({val, val});
            }
        }

        void pop()
        {

            stack.pop_front();

        }

        int top()
        {
            auto it = stack.begin();
            return it->first;
        }

        int getMin()
        {

            auto it = stack.begin();
            return it->second;

        }

};


std::vector<int> nextGreaterTemperature(std::vector<int> temps)
{
    std::stack<int> st;
    std::vector<int> result (temps.size(), 0);

    st.push((int)temps.size()-1);




    for(int i = (int)temps.size()-2; i >= 0; i--)
    {

        while(st.size() > 0 && temps[i] >= temps[st.top()] )
        {
            st.pop();
        }
        
        if(!st.empty())
        {
            result[i] = st.top() - i;
        }
        st.push(i);

    }

    return result;
}


bool ValidParenthesis(std::string s)
{
    std::stack<char> st;

    std::unordered_set<char> open_parenthesis = {'(', '[', '{'};

    std::unordered_map<char, char> mp = {
        {')', '('},
        {'}', '{'},
        {']', '['}
    };

    for(int i = 0; i < (int)s.length(); i++)
    {
        if(open_parenthesis.count(s[i]))
        {
            st.push(s[i]);
        }
        else
        {
            if(st.empty())
                return false;

            if(mp[s[i]] != st.top())
                return false;

            st.pop();
        }
    }

    return st.empty();
}



std::string decodeString(std::string s)
{
    int repeatedNum = 0;
    std::string current = "";
    std::stack<std::pair<int, std::string>> st;

    for(int i = 0; i<s.length(); i++)
    {
        if(std::isdigit(static_cast<unsigned char>(s[i])))
        {
            repeatedNum = repeatedNum * 10 + (s[i] - '0'); 
        }

        else if(s[i] == '[')
        {
            st.push({repeatedNum, current});
            repeatedNum = 0;
            current = "";
        }

        else if(s[i] == ']')
        {

            int count = st.top().first;
            std::string concat_a = "";

            for (int i = 0; i < count; i++)
            {
                 concat_a += current;
            }

            current = st.top().second + concat_a;
            st.pop();
        }

        else{
            current += s[i];
        }
    }
}