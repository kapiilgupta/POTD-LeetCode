class Solution {
public:
    //Optimised by tracking lastIndex
    long long appealSum(string s) {
        int n = s.size();
        vector<int> lastIdx(26, -1);
        long long ans = 0;

        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            ans += 1ll * (i - lastIdx[c]) * (n - i);
            lastIdx[c] = i;
        }

        return ans;
    }

    //Brute for e gives TLE
    // long long appealSum(string s) {
    //     long long sum = 0;
    //     unordered_set<char> m;
    //     for(int i = 0 ; i < s.size(); i++){
    //         m.clear();
    //         for(int j = i; j < s.size(); j++){
    //             m.insert(s[j]);
    //             sum += m.size();
    //         }
    //     }
    //     return sum;
    // }
};