/**
 19.02.2026 16:29:58
**/
#include <bits/stdc++.h>
using namespace std;

/*mayi sarvani karmäni
sannyasyädhyätma-cetasä
niräsir nirmamo bhütvä
yudhyasva vigata-jvarah

While they generate, I iterate.
*/
#define ll long long 
#define ld long double
#define EPS 1e-9
#define sz(x) ((int) x.size());
#define all(x) (x).begin(), (x).end()

template<class Fun> class y_combinator_result {
    Fun fun_;
public:
    template<class T> explicit y_combinator_result(T &&fun): fun_(std::forward<T>(fun)) {}
    template<class ...Args> decltype(auto) operator()(Args &&...args) { return fun_(std::ref(*this), std::forward<Args>(args)...); }
};
template<class Fun> decltype(auto) y_combinator(Fun &&fun) { return y_combinator_result<std::decay_t<Fun>>(std::forward<Fun>(fun)); }

template < typename T = int > istream& operator >> (istream &in, vector < T > &v) {
    for (auto &x : v) in >> x;
    return in;
}
template < typename T = int > ostream& operator << (ostream &out, const vector < T > &v) { 
    for (const T &x : v) out << x << ' '; 
    return out;
}

const int INFI = 1e9 + 5;
const ll INFL = 1e18 + 5;

void yes() { cout<<"YES\n"; }
void no() { cout<<"NO\n"; }


int N;
vector<int> adj[N];
int f[N], g[N], diameter;

void dfs(int V, int pV) {
    vector<int> fvalues;
    for(auto v : adj[V]) {
        if(v == pV) continue;
        dfs(v, V);
        fvalues.push_back(f[v]);
    }
    sort(all(fvalues));
    f[V] = 1;
    if(not fValues.empty()) f[V] += fValues.back();

    if(fValues.size()>=2)
         g[V] = 2 + fValues.back() + fValues[fValues.size()-2];

    diameter = max(diameter, max(f[V], g[V]));
}
void solve(){

	
}   

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int t;cin>>t;while(t--)
    solve();
}