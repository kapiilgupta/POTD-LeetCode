class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0, x = 0, c = 0;
        while(i < words.size() && x < s.size()){
            for(int j = 0 ; j < words[i].size(); j++){
                if(x >= s.size() || words[i][j] != s[x]) return false;
                x++;
                c++;
            }
            i++;
        }        
        return c >= s.size();
    }
};