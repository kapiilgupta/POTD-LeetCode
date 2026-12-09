class Solution {
public:
    int n;
    bool check(string &c, string &sub, unordered_map<char, vector<char>> &m){
        
        int i = 0;
        while(i < n){
            bool find = false;
            if(c[i] != sub[i]) {
                if(m.find(c[i]) == m.end())   break;

                for(auto &ch: m[c[i]]){
                    if(ch == sub[i]){
                        find = true;
                        break;
                    }
                }

                if(!find) break;
            }

            i++;
        }

        if(i == n) return true;

        return false;
    }

    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        n = sub.size();
        int ms = s.size();
        unordered_map<char, vector<char>> m;
        for(auto &i: mappings){
            m[i[1]].push_back(i[0]);
        }

        for(int i = 0 ; i < ms-n+1; i++){
            string c = s.substr(i, sub.size());
            if(check(c, sub, m)) return true;
        }
        return false;

    }
};