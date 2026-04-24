#include <bits/stdc++.h>
using namespace std;

static vector<long long> extract_ints(const string &s){
    vector<long long> nums;
    long long sign = 1, val = 0; bool in = false; bool neg = false;
    for(size_t i=0;i<s.size();++i){
        char c=s[i];
        if(c=='-' && !in){ neg=true; }
        else if(isdigit(static_cast<unsigned char>(c))){
            if(!in){ in=true; val=0; sign = neg? -1:1; }
            val = val*10 + (c-'0');
        }else{
            if(in){ nums.push_back(sign*val); }
            in=false; neg=false; val=0; sign=1;
        }
    }
    if(in){ nums.push_back(sign*val); }
    return nums;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read entire stdin
    std::string input, line;
    {
        std::ostringstream oss;
        oss<<cin.rdbuf();
        input = oss.str();
    }
    if(input.empty()) return 0;

    // Try to extract numbers inside the first [...] as array
    vector<long long> arr;
    long long cnt = -1;

    size_t lb = input.find('[');
    size_t rb = string::npos;
    if(lb!=string::npos) rb = input.find(']', lb+1);
    if(lb!=string::npos && rb!=string::npos && rb>lb){
        string inside = input.substr(lb+1, rb-lb-1);
        arr = extract_ints(inside);
        // find cnt explicitly by key or as last number after ']'
        // search for pattern "cnt" then digits
        std::regex re_cnt("cnt\\s*=\\s*(-?\\d+)");
        std::smatch m;
        string after = input.substr(rb+1);
        if(std::regex_search(after, m, re_cnt)){
            cnt = stoll(m[1]);
        }else{
            // fallback: extract all ints from 'after', take last as cnt
            auto rest = extract_ints(after);
            if(!rest.empty()) cnt = rest.back();
        }
    }

    if(arr.empty() || cnt==-1){
        // Fallback: extract all ints; take last as cnt, preceding as array
        auto nums = extract_ints(input);
        if(nums.size()>=1){
            cnt = (int)nums.back();
            nums.pop_back();
            arr.assign(nums.begin(), nums.end());
        }
    }

    if(arr.empty()) return 0; // nothing to output
    int n = (int)arr.size();
    if(cnt < 1) cnt = 1;
    if(cnt > n) cnt = n;

    // kth largest => index n-cnt in sorted ascending order
    int idx = n - (int)cnt; // 0-based
    nth_element(arr.begin(), arr.begin()+idx, arr.end());
    long long ans = arr[idx];

    cout << ans << "\n";
    return 0;
}
