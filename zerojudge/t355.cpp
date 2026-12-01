#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define fastio ios::sync_with_stdio(0), cin.tie(0), cout.tie(0)
#define F first
#define S second
#define EB emplace_back	
#define PB push_back
#define siz(v) ((int)v.size())  
#define ALL(x) x.begin(), x.end()
#define rall(x) x.rbegin(),x.rend()

template<typename T> using vec = vector<T>;
template <class T> bool chmin(T &a, T b) { return (b < a and (a = b, true)); }
template <class T> bool chmax(T &a, T b) { return (a < b and (a = b, true)); }
template <class T> inline constexpr T inf = numeric_limits<T>::max() / 2;

const int MOD =  1000000007;
const double PI = 3.14159265358979323846;
const double EPS = 1e-9;
const int xx[8] = {0,1,0,-1,1,1,-1,-1};
const int yy[8] = {1,0,-1,0,1,-1,-1,1};

void pmod(ll &a, ll b) { a = ((a + b) % MOD + MOD) % MOD; }
void mmod(ll &a, ll b) { a = ((a - b) % MOD + MOD) % MOD; }
void tmod(ll &a, ll b) { a = (a * b) % MOD; }
ll POW(ll a, ll b, ll mod = MOD) {
    ll res = 1; a %= mod;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

#define pii pair<int,int>
#define pll pair<ll, ll>

#ifdef LOCAL
template<class T, class = void>
struct is_container : false_type {};
template<class T>
struct is_container<T, void_t<decltype(begin(declval<T>()))>> : true_type {};

template<class A, class B>
ostream& operator<<(ostream& os, const pair<A,B>& p) {
    return os << "(" << p.first << ", " << p.second << ")";
}

template<class T, enable_if_t<is_container<T>::value && !is_same<T, string>::value, int> = 0>
ostream& operator<<(ostream& os, const T& v) {
    os << "{";
    bool first = true;
    for (auto& x : v) {
        if (!first) os << ", ";
        os << x;
        first = false;
    }
    return os << "}";
}

template<class... T> void dbg(T...x) {
    char e{};
    ((cerr << e << x, e = ' '), ...);
}
#define debug(...) dbg(#__VA_ARGS__, '=', __VA_ARGS__, '\n')
#else
#define debug(...) ((void)0)
#endif

void solve(){
    int n, m; cin>>n>>m;
    vec<vec<char>> v(n, vec<char>(m));
    pii start, end;
    for(int i=0;i<n;i++) {
        for(int j=0;j<m;j++) {
            cin>>v[i][j];
            if(v[i][j]=='S') start = make_pair(i,j);
            if(v[i][j]=='E') end = make_pair(i,j);
        }
    }
    vec<vec<int>> dist(n, vec<int>(m)), state(n, vec<int>(m,-1));
    queue<pii> q;
    dist[start.F][start.S] = 0;
    state[start.F][start.S] = 0;
    q.push(start);
    while(!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        if(make_pair(x,y)==end&&state[x][y]==2) {
            cout<<dist[x][y]<<endl;
            return;
        }
        for(int i=0;i<4;i++) {
            int nx = x+xx[i], ny = y+yy[i];
            if(nx<0||n<=nx||ny<0||m<=ny||v[nx][ny]=='#') continue;
            if(state[x][y]<=state[nx][ny]) continue;

            if(state[x][y]==0&&v[nx][ny]=='D') state[nx][ny] = 1;
            else if(state[x][y]==1&&v[nx][ny]=='B') state[nx][ny] = 2;
            else state[nx][ny] = state[x][y];
            dist[nx][ny] = dist[x][y]+1;

            q.push({nx,ny});
        }
    }
    cout<<-1<<endl;
    
}


signed main(){
    fastio;
	int t=1; //cin>>t;
	while(t--) solve();
}