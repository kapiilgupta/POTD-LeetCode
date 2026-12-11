class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.length(), m = t.length();
        if(n > m) return false;
        
        vector<int> pre(n, m);
        int idx = 0;
        for(int i = 0 ; i  < n ; i++){
            while(idx < m && t[idx] != s[i])idx++;
            
            if(idx < m){
                pre[i] = idx;
                idx++;
            }
        }
        if(pre[n-1] < m) return true;

        vector<int> suf(n, -1);
        idx = m-1;
        for(int i = n-1; i >= 0; i--){
            while(idx >= 0 && t[idx] != s[i]) idx--;

            if(idx >= 0){
                suf[i] = idx;
                idx--;
            }
        }

        for(int i = 0 ; i < n ; i++){
            int a = i == 0 ? -1 : pre[i-1];
            int b = i == n-1 ? m : suf[i+1];

            if(a < b && (b - a > 1)) return true;
        }

        return false;
        
    }
};