#include <vector>
#include <iterator>
#include <algorithm>



std::vector<std::vector<int>> mergeIntervals(std::vector<std::vector<int>> intervals)
{

    std::sort(intervals.begin(), intervals.end());
    std::vector<std::vector<int>> result;
    std::vector<int> current = intervals[0];

    for(int i=1; i<(int)intervals.size(); i++)
    {
        if(current.back() >= intervals[i].front())
        {
            int greater_endpoint = std::max(current.back(), intervals[i].back());
            current.back() = greater_endpoint;
        }
        else{
            result.push_back(current);
            current = intervals[i];
        }
    }

    result.push_back(current);

    return result;

}


std::vector<std::vector<int>> insert( std::vector<std::vector<int>>& intervals, std::vector<int>& newInterval)
{

    bool inserted = false;
    for(int i = 0; i<(int)intervals.size(); i++)
    {
        if(newInterval.front() <= intervals[i].front())  
        {
            intervals.insert(intervals.begin() + i, newInterval);
            inserted = true;
            break;
        }
    }

    if(!inserted)
    {
        intervals.push_back(newInterval);
    }



    std::vector<std::vector<int>> result;
    std::vector<int> current = intervals[0];

    for(int i=1; i<(int)intervals.size(); i++)
    {
        if(current.back() >= intervals[i].front())
        {
            int greater_endpoint = std::max(current.back(), intervals[i].back());
            current.back() = greater_endpoint;
        }
        else{
            result.push_back(current);
            current = intervals[i];
        }
    }

    result.push_back(current);


    return result;

}

int eraseOverlapIntervals(std::vector<std::vector<int>>& intervals)
{
    std::sort(intervals.begin(), intervals.end());

    int remove = 0;
    std::vector<int> current = intervals[0];

    for(int i=1; i<(int)intervals.size(); i++)
    {
        if(current.back() > intervals[i].front())
        {
            remove++;
            current.back() = std::min(current.back(), intervals[i].back());

        }
        else{
            current = intervals[i];
        }

    }

    return remove;

}


int binarySearch(std::vector<int>& num, int target)
{

    int low = 0;
    int high = (int)num.size() - 1;
    int mid = (low + high) / 2;

    while(low <= high)
    {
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

        mid = (high + low) / 2;

    }


    return -1;
}



// Index of the smallest element (where the rotation starts)
int findStart(const std::vector<int>& nums)
{
    int low = 0;
    int high = (int)nums.size() - 1;

    while (low < high)
    {
        int mid = low + (high - low) / 2;

        if (nums[mid] > nums[high])
            low = mid + 1;    // drop is to the right of mid
        else
            high = mid;       // mid itself could be the smallest
    }

    return low;
}