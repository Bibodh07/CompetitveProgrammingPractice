#include <vector>
#include <algorithm>
#include <numeric>

int findStart(std::vector<int>& nums)
{
    int l = 0; int r = (int)nums.size()-1;
    
    while(l < r)
    {
        int mid = l + (r - l) / 2;

        if(nums[mid] > nums[r])
        {
            l = mid+1;
        }
        else{
            r = mid;
        }
    }

    return l;
}

int binarySearch(std::vector<int>& num, int target, int l, int r)
{

    int low = l;
    int high = r;


    while(low <= high)
    {
        int mid = low + (high - low) / 2;
        if(num[mid] < target)
        {
            low = mid +1;
        }
        else if(num[mid] > target)
        {
            high = mid-1;
        }
        else{
            return mid;
        }



    }


    return -1;
}

int search(std::vector<int>& nums, int target) {

    int result = -1;
    if(nums.size() == 0)
    {
        return -1;
    }


    if((int)nums.size() == 1)
    {
        return (nums[0] == target) ? 0 : -1;
    }




    int pivot = findStart(nums);

    if(target > nums.back())
    {
        result = binarySearch(nums, target, 0, pivot-1);
    }
    else{
        result = binarySearch(nums, target, pivot, nums.size()-1);
    }

    return result;
}



long long ceil_div(long long a, long long b) {
    return (a + b - 1) / b;
}

bool doesWork(std::vector<int>& nums, int hours, int k)
{
    long long total_hours = 0;

    for(int i = 0; i < (int)nums.size(); i++)
    {

        total_hours += ceil_div(nums[i], k);

    }

    return (total_hours > hours)? false: true;

}



int findLeasthours(int lowerBound, int upperBound, std::vector<int>& nums, int hours)
{


    int l = lowerBound;
    int r = upperBound;
    while(l < r)
    {

        int mid = l + (r - l) / 2;

        if(doesWork(nums, hours, mid))
        {
            r = mid;
        }
        else{
            l = mid+1;
        }

    }

    return r;
}


int minEatingSpeed(std::vector<int>& piles, int h) 
{

    int upperBound = *std::max_element(piles.begin(), piles.end());
    long long sum = std::accumulate(piles.begin(), piles.end(), 0LL); ;
    int lowerBound = ceil_div(sum, h);

    int result = findLeasthours(lowerBound, upperBound, piles, h);


    return result;

    
}