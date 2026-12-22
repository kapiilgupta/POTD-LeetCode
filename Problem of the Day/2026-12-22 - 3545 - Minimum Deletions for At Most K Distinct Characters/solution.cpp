class Solution {
public:
    int minDeletion(string s, int k) {
        vector<pair<char,int>> freq(26);
        for(char &c: s){
            int idx = c - 'a';
            int prev = freq[idx].second;
            freq[idx] = {c, prev+1};
        }


        sort(freq.begin(), freq.end(), [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second < b.second;
            return a.first < b.first; 
        });
      
        int ans = 0;
        for(int i = 0 ; i < 26; i++){
            if(freq[i].first && freq[i].second == 0) continue;
            else{
                ans += freq[i].second;
                int size = 25 - i;
                if(size <= k) return ans;
            }
        }
        return ans;
    }
};