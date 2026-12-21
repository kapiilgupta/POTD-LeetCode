class Solution {
public:
    //Brute force appproach having time complexity of O(N^2)
    long long subArrayRanges(vector<int>& nums) {
        long long ans = 0;
        for(int i = 0 ; i < nums.size() ; i++){
            int minEL = INT_MAX, maxEL = INT_MIN;
            for(int j = i ; j < nums.size() ; j++){
                minEL = min(minEL, nums[j]);
                maxEL = max(maxEL, nums[j]);

                ans += (maxEL - minEL);
            }
        }
        return ans;
    }
};