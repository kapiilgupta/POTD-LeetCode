class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> ans;

        sort(bulbs.begin(), bulbs.end());
        int curr = bulbs[0];
        int c = 1;
        for(int i = 1 ; i < bulbs.size(); i++){
            if(bulbs[i] == curr) c++;
            else{
                if(c % 2 != 0) ans.push_back(curr);
                c = 1;
                curr = bulbs[i];
            }
        }
        
        if(c % 2 != 0) ans.push_back(curr);
        return ans;
    }
};
