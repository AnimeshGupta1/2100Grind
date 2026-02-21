/**
 * 21.02.2026 16:57
**/
#include <bits/stdc++.h>
using namespace std;

/*mayi sarvani karmāni
sannyasyādhyātma-cetasā
nirāśīr nirmamo bhūtvā
yudhyasva vigata-jvarah

While they generate, I iterate.
*/

#define ll long long
#define ld long double
#define EPS 1e-9
#define sz(x) ((int) x.size())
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

void yes() { cout << "YES\n"; }
void no() { cout << "NO\n"; }

const int mod = 1e9 + 7;

const int MAXN = 50005;
const int MAXK = 105;

long long dp[MAXN][MAXK];
void solve() {
    int n, k; cin >> n >> k;
    vector<int> cost(n);
    for(int i=0; i<n; i++) {
        cin >> cost[i];
    }
    vector<vector<int>> gr(n+1, vector<int>());
    vector<bool> vis(n+1, false);
    for(int i=0; i<n-1; i++) {
        int u, v; cin >> u >> v;
        u--, v--;
        gr[u].push_back(v);
        gr[v].push_back(u);
    }
    memset(dp, 0, sizeof(dp));

    auto dfs = y_combinator([&](const auto &self, int node)->void {
        if(cost[node] <= k) dp[node][cost[node]] = 1;
        vis[node] = 1;
        for(auto &nbr : gr[node]) {
            if(vis[nbr]) continue;
            self(nbr);
            vector<long long> temp(k+1, 0);
            for(int s=0; s<=k; s++)
                temp[s] = dp[node][s];
            for(int s=0; s<=k; s++) {
                if(dp[node][s]==0) continue;
                for(int t=0; t+s<=k; t++) {
                    if(dp[nbr][t]==0) continue;
                    temp[s+t] = (temp[s+t] + dp[node][s] * dp[nbr][t]) % mod;
                }
            }
            for(int s=0; s<=k; s++)
                dp[node][s] = temp[s];
        }
    });

    dfs(0);
    long long ans = 0LL;
    for(int node = 0; node < n; node++){
        ans += dp[node][k];
        ans %= mod;
    }

    cout << ans << endl;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int t; cin >> t; while(t--)
    solve();
}