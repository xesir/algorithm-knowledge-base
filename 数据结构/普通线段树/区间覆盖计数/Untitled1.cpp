#include<vector>
#include<iostream>
#include<algorithm>
using namespace std;
struct node
{
	int vis, n_count;
	node():vis(0),n_count(0) {}
	node(int a,int b):vis(a),n_count(b) {}
};
vector<node> tree;

inline void pushup(int rt, int l, int r)
{
	if (tree[rt].vis > 0) tree[rt].n_count = r - l + 1;
	else if (l == r) tree[rt].n_count = 0;
	else tree[rt].n_count = tree[rt << 1].n_count + tree[(rt << 1) | 1].n_count;
}

void _set(int rt, int l, int r, const int ql, const int qr, const int k)
{
	if (l > qr || r < ql) return;
	if (ql <= l && qr >= r)
	{
		tree[rt].vis += k;
		pushup(rt, l, r);
		return;
	}
	int mid = (l + r) >> 1;
	_set((rt << 1), l, mid, ql, qr, k);
	_set((rt << 1) | 1, mid + 1, r, ql, qr, k);
	pushup(rt, l, r);
}

int _get(int rt, int l, int r, const int ql, const int qr)
{
	if (l > qr || r < ql) return 0;
	if (tree[rt].vis > 0) return min(r, qr) - max(l, ql) + 1;
	if (ql <= l && qr >= r) return tree[rt].n_count;

	int mid = (l + r) >> 1;
	return _get(rt << 1, l, mid, ql, qr) + _get((rt << 1) | 1, mid + 1, r, ql, qr);
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);
	int n, m;
	cin >> n >> m;
	tree.assign(4 * n + 1, {});
	for (int i = 1; i <= m; i++)
	{
		int op;
		cin >> op;
		if (op == 1)
		{
			int ql, qr, k;
			cin >> ql >> qr >> k;
			_set(1, 1, n, ql, qr, k);
		}
		else if (op == 2)
		{
			int ql, qr;
			cin >> ql >> qr;
			cout << _get(1, 1, n, ql, qr) << '\n';
		}
	}
	return 0;
}
