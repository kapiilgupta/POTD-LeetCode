class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        vector<long long> pre(n, 0);
        pre[0] =  nums[0];
        for(int i = 1 ; i < n ; i++)pre[i] = pre[i-1] + nums[i];
        

        int minIdx = n+1, minVal = INT_MAX;
        for(int i = 0 ; i < n ; i++){
            int first = pre[i] / (i+1);         
            int sec = (i != n-1)? (pre[n-1] - pre[i]) / (n-i-1) : 0;

            int diff = abs(first - sec);

            if(diff < minVal){
                minVal = diff;
                minIdx = i;
            }
        }

        return minIdx;
    }
};