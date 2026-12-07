class Solution {
public:
    int minimumBuckets(string s) {
        int ans = 0, lastIdx = -2;
        for(int i = 0; i < s.size(); i++){
            if(s[i] == 'H'){
                if(lastIdx != i-1){
                    if(i+1 < s.size() && s[i+1] == '.'){
                        ans++;
                        lastIdx = i+1;
                    }
                    else if( i > 0 && s[i-1] == '.'){
                        ans++;
                        lastIdx = i-1;
                    }
                    else return -1;
                }
            } 
        }

        return ans;
    }
};