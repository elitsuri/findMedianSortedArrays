#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class Solution 
{
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2)
    {
        if (nums1.size() > nums2.size())
            return findMedianSortedArrays(nums2, nums1);
        
        int m = (int)nums1.size();
        int n = (int)nums2.size();

        int low = 0;
        int high = m;

        while (low <= high) 
        {
            int i = (low + high) / 2;             
            int j = (m + n + 1) / 2 - i;           

            int left1 = (i == 0) ? INT_MIN : nums1[i - 1];
            int right1 = (i == m) ? INT_MAX : nums1[i];

            int left2 = (j == 0) ? INT_MIN : nums2[j - 1];
            int right2 = (j == n) ? INT_MAX : nums2[j];

            if (left1 <= right2 && left2 <= right1) 
            {
                if ((m + n) % 2 == 0) 
                {
                    int leftMax = max(left1, left2);
                    int rightMin = min(right1, right2);
                    return (leftMax + rightMin) / 2.0;
                }
                else 
                    return (double)max(left1, left2);
                
            }
            else if (left1 > right2) 
                high = i - 1;

            else 
                low = i + 1;            
        }
        return 0.0;
    }
};

void runExample(vector<int> nums1, vector<int> nums2) 
{
    Solution sol;
    double median = sol.findMedianSortedArrays(nums1, nums2);

    cout << "nums1 = [";
    for (int i = 0; i < (int)nums1.size(); ++i) 
    {
        cout << nums1[i];
        if (i + 1 < (int)nums1.size()) cout << ", ";
    }
    cout << "], nums2 = [";
    for (int i = 0; i < (int)nums2.size(); ++i) 
    {
        cout << nums2[i];
        if (i + 1 < (int)nums2.size()) cout << ", ";
    }
    cout << "]" << endl;

    cout << "Median = " << median << endl;
    cout << "----------------------------------------" << endl;
}

int main() 
{
    runExample({ 1, 3 }, { 2 });
    runExample({ 1, 2 }, { 3, 4 }); 
    runExample({}, { 1, 2, 3, 4, 5 }); 
    runExample({ 1, 3, 8, 9, 15 }, { 7, 11, 18, 19, 21, 25 });

    return 0;
}
