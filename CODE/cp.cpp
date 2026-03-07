
#include<bits/stdc++.h>
using namespace std;
 
// #include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
// using namespace __gnu_pbds;
// typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> pbds;
//set + *A.find_by_order, A.order_of_key, (pbds A),(less,greater,less_equal)
//A.insert, A.erase,s.clear,s.size, ele=*A.upper_bound, ele=*A.lower_bound, pos=s.find(3)
//for(auto i:A) cout<<i;for(auto it=s.begin();it!=s.end();it++) cout<<*it; 

//sort(freq.begin(), freq.end());
//sort(freq.begin(), freq.end(), greater<int>());

// Data Structure in which Elements are always sorted
// set<int>
// set<int, greater<int>>
// maxHeap: priority_queue<int> mxh 
// minHeap: priority_queue<int ,vt<int>, greater<int>> mih 

 
typedef long long           ll;
typedef unsigned long long  ull;
typedef long double         ld;              
#define FIO                 ios_base::sync_with_stdio(false);cin.tie(NULL);
#define endl                '\n'
#define pb                  push_back
#define eb                  emplace_back
#define in                  insert
#define F                   first 
#define S                   second
#define ump                 unordered_map 
#define vt                  vector
#define vll                 vector<ll>
#define pll                 pair<ll,ll>
#define vpll                vector<pll>
#define vvll                vector<vll>
#define all(v)              v.begin(),v.end()
#define rall(v)             v.rbegin(), v.rend()
#define w(t)                ll t=1;cin>>t;while(t--)
#define FOR(i,n)            for(ll i=0;i<n;i++)
#define REV(i,n)            for(ll i=n-1;i>=0;i--)
#define ffor(i,a,b)         for(ll i=a;i<=b;i++)
#define rfor(i,a,b)         for(ll i=b;i>=a;i--)
#define it(i,v)             for(auto i=v.begin();i!=v.end();i++)
#define fps(x,y)            fixed << setprecision(y) << x
#define setbits(x)          __buildin_popcount(x)
#define MAX                 1000001
#define INF                 0x3f
const ll mod=               1e9+7;
const double pi=            3.1415926536;
ll powerm(ll, ll, ll);
ll power(ll, ll);
ll dx[]={-1,0,1,0}; //urdl
ll dy[]={0,1,0,-1};
//cout<<"Case #"<<test<<": "<<ans;
 
/* ---------------------------------- debug start--------------------------------- */
 
void _print(int x) {cerr << x;}
void _print(long x) {cerr << x;}
void _print(long long x) {cerr << x;}
void __print(unsigned x) {cerr << x;}
void __print(unsigned long x) {cerr << x;}
void __print(unsigned long long x) {cerr << x;}
void __print(float x) {cerr << x;}
void __print(double x) {cerr << x;}
void __print(long double x) {cerr << x;}
void _print(char t) {cerr << t;}
void _print(string t) {cerr << t;} 
void _print(bool t) {cerr << t;}
 
template <class T, class V> void _print(pair <T, V> p) {cerr << "{"; _print(p.first); cerr << ","; _print(p.second); cerr << "}";}
template <class T> void _print(vector <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T> void _print(set <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T> void _print(multiset <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T, class V> void _print(map <T, V> v) {cerr << "[ "; for (auto i : v) {_print(i); cerr << " ";} cerr << "]";}
 
#ifndef ONLINE_JUDGE
#define dbg(x) cerr << #x <<" "; _print(x); cerr << endl;
#else
#define dbg(x);
#endif
 
 
/* -------------------------------- debug end -------------------------------- */
 
 
void solve(){
  
}
 
 
 
int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    FIO
    ll t=1;
    cin>>t;
    while(t--){
        solve();
    }
    return(0);
}
 
 
 
 
 
ll power(ll a,ll n){
    ll res=1;
    while(n){
        if(n%2==0) {a*=a;n/=2;}
        else {res*=a; n--;}
    }
    return res;
}
ll powerm(ll a,ll n,ll m=mod){
    ll res=1;
    a=a%m;
    while(n){
        if(n%2==0) {a=(a*a)%m; n=n/2;}
        else {res=(res*a)%m; n--;}
    }
    return (res);
    //hello
}
 