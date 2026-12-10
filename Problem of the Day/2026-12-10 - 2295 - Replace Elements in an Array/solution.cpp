class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int,int> m;
        for(int i = 0 ; i < nums.size() ; i++) m[nums[i]] = i;

        for(auto &p: operations){
            int idx = m[p[0]];
            nums[idx] = p[1];

            m.erase(p[0]);
            m[p[1]] = idx;
        }

        return nums;
    }

    //Brute force
    // vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
    //     for(auto &p: operations){
    //         for(int i = 0 ; i < nums.size(); i++){
    //             if(nums[i] == p[0]){
    //                 nums[i] = p[1];
    //                 break; 
    //             }
    //         }
    //     }

    //     return nums;
    // }
};