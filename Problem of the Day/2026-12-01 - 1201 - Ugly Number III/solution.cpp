class Solution {
    typedef long long ll;
public:
    ll gcd(ll a, ll b){
        if(a == 0) return b;
        return gcd(b % a, a);
    }

    ll lcm(ll a, ll b){
        return (a / gcd(a,b)) * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        ll st = min({a,b,c});
        ll ed = 2000000000ll;

        while(st < ed){
            ll mid = st + (ed - st) / 2;

            ll inclusion = (mid/a) + (mid/b) + (mid/c);
            ll exclusion = (mid / lcm(a,b)) + (mid / lcm(b,c)) + (mid / lcm(c,a));
            ll all = (mid / lcm(a, lcm(b,c)));

            ll ans = inclusion - exclusion + all;
            if(ans < n) st = mid+1;
            else ed = mid;
        }

        return st;
    }

    //Brute force by checking each and every number
    // int nthUglyNumber(int n, int a, int b, int c) {
    //     long long low = min({a,b,c});
    //     while(n--){
    //         while(low % a != 0 && low % b != 0 && low % c != 0)low++; 
    //         low++;
    //     }
    //     return low-1;
    // }
};