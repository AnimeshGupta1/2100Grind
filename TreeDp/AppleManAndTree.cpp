/**
 19.02.2026 19:18:27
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
    template<class ...Args> decltype(auto) operator()(Args &&...args) {return fun_(std::ref(*this), std::forward<Args>(args)...); }
};
template<class Fun> decltype(auto) y_combinator(Fun &&fun) {return y_combinator_result<std::decay_t<Fun>>(std::forward<Fun>(fun)); }

template <typename T = int> istream& operator >> (istream &in, vector < T> &v) {for (auto &x : v) in >> x;
    return in;
}
template <typename T = int> ostream& operator <<(ostream &out, const vector < T> &v) {for (const T &x : v) out <<x <<' '; 
    return out;
}

const int INFI = 1e9 + 5;
const ll INFL = 1e18 + 5;

const int mod = 1e9 + 7;

void yes() { cout<<"YES\n";}
void no() { cout<<"NO\n";}

void solve(){int n; cin>> n;
	int node = -1;
	vector<vector<int>> gr(n+1, vector<int>());
	vector<int> col(n), ans;
	vector<bool> vis(n, false);
	for(int i=0; i<n-1; i++) {
		int u = i + 1;
		int v; cin >> v;
		gr[u].push_back(v);
		gr[v].push_back(u);
	}
	
	for(int i=0; i<n; i++) {
		cin>> col[i];
		if(col[i] == 1) node = i;
	}
	if(node == -1) {
		cout << 0 << endl; 
		return;
	}
	// for each black node, calculating just the distance to it's parent black node 
	// will suffice, if there is no black node in parent nodes, 

	auto dfs = y_combinator([&](const auto &self, int node, int par, int dist)->void{
		for(auto &nbr : gr[node]) {
			if(nbr == par) continue;
			if(col[nbr] == 1) {ans.push_back(dist + 1);
				self(nbr, node, 0);
			}else
				self(nbr, node, dist + 1);
		}
	});

	int res = 1;
	for(auto &x : ans) {
		res = res * (x - 1) % mod;
	}
	cout <<res << endl;
}

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    solve();
}