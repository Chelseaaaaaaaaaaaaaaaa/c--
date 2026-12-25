#include <bits/stdc++.h>
using namespace std;

bool check(vector<int> &vec,int h, int K, int L){
    long long total = 0;
    for(int i=0; i<h;i++){      
        int a = max(0,h-vec[i]);

        if(a>K){
            return false;
        }

        total += a;
        
    }

    return total <= 1ll*K*L;
}
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(nullptr), cout.tie(nullptr);
    int N,K,L;
    cin >> N >> K >> L;

    vector<int> vec;
    for(int i=0;i<N;i++){
        int num;
        cin >> num;
        vec.push_back(num);
    }

    sort(vec.begin(), vec.end(), greater<int>());

    int l=0;
    int r=N;
    int ans = 0;

    while(l<=r){
        int mid = (l+r)/2;

        if(check(vec,mid,K,L)){
            ans = mid;
            l=mid+1;
        }else{
            r = mid-1;
        }
    }

    cout << ans << "\n";

    return 0;


    return 0
    ;
}