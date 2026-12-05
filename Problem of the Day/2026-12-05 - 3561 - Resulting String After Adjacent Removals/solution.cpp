class Solution {
public:
    string resultingString(string s) {
        string st = "";
        for(auto &c: s){
            if(st.size()){
                int diff = abs(st.back() - c);
                if(diff == 1 || diff == 25) {
                    st.pop_back(); continue;
                }
            }
            st += c;
        }

        return st;
    }
};