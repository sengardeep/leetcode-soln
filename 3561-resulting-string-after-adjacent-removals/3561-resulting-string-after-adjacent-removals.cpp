class Solution {
public:
    string resultingString(string s) {
        int n=s.size();
        stack<char> stack;
        string ans;
        auto check = [&](char a,char b){
            int diff = abs((a-'a')-(b-'a'));
            if(diff==1 || diff==25) return 1;
            return 0;
        };
        for(char c : s){
            if(!stack.empty() && check(stack.top(),c)){
                stack.pop();
                ans.pop_back();
            }
            else {
                ans += c;
                stack.push(c);
            }
        }
        return ans;
    }
};