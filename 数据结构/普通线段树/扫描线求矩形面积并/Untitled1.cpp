#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
const int INF = 0x3f3f3f3f;
struct rect
{
	int l, r, h;
	int vis; // 1: 加入  ,  -1 : 删除

	rect(int m_l, int m_r, int m_h, int m_v)
	{
		this->l = m_l;
		this->r = m_r;
		this->h = m_h;
		this->vis = m_v;
	}
	bool operator< (const rect& t) const
	{
		return this->h < t.h;
	}
};
struct node
{
	int l, r, val;
	int n_count;
	node()
	{
		this->val = 0;
		this->n_count = 0;
	}
};
vector<rect> rect_arr;
vector<int> x_arr;
vector<node> tree_arr;
void init(int n)
{
	//rect_arr.clear();
	rect_arr.reserve(2 * n + 2);
	rect_arr.emplace_back(-INF, -INF, -INF, -INF);

	//x_arr.clear();
	x_arr.reserve(2 * n + 1);
	x_arr.emplace_back(-INF);
}

void init_tree_1(int rt, int l, int r, const vector<pair<int, int>>& tmp)
{
	if (l == r)
	{
		tree_arr[rt].l = tmp[l].first;
		tree_arr[rt].r = tmp[r].second;
		return;
	}
	int mid = (l + r) >> 1;
	int rt_l = rt << 1, rt_r = (rt << 1) + 1;
	init_tree_1(rt_l, l, mid, tmp);
	init_tree_1(rt_r, mid + 1, r, tmp);
	tree_arr[rt].l = tree_arr[rt_l].l;
	tree_arr[rt].r = tree_arr[rt_r].r;
}

int init_tree()
{
	//创建临时区间数组
	vector<pair<int, int>> tmp;
	int len = x_arr.size();
	tmp.reserve(2 * len + 1);
	tmp.emplace_back(-INF, -INF);

	//将离散化的点转换为区间  (离散化后是点，直接开线段树会端点多次计算)
	int pre = x_arr[1];
	tmp.emplace_back(x_arr[1], x_arr[1]);
	for (int i = 2; i < len; i++)
	{
		if (pre + 1 == x_arr[i]) tmp.emplace_back(x_arr[i], x_arr[i]);
		else
		{
			tmp.emplace_back(pre + 1, x_arr[i] - 1);
			tmp.emplace_back(x_arr[i], x_arr[i]);
		}
		pre = x_arr[i];
	}

	//线段树初始化
	int sz = tmp.size() - 1;
	tree_arr.assign(sz * 4 + 1, {});
	init_tree_1(1, 1, sz, tmp);

	return sz;
}

inline void pushup(int rt, int l, int r)
{
	if (tree_arr[rt].val > 0) tree_arr[rt].n_count = tree_arr[rt].r - tree_arr[rt].l + 1;
	else if (l == r) tree_arr[rt].n_count = 0;
	else tree_arr[rt].n_count = tree_arr[(rt << 1)].n_count + tree_arr[(rt << 1) | 1].n_count;

}

void tree_set(int rt, int l, int r, const int ml, const int mr, const int k)
{
	int t_l = tree_arr[rt].l, t_r = tree_arr[rt].r;
	if (t_r < ml || t_l > mr) return;
	if (ml <= t_l && mr >= t_r)
	{
		tree_arr[rt].val += k;
		pushup(rt, l, r);
		return;
	}

	int mid = (l + r) / 2;
	tree_set(rt << 1, l, mid, ml, mr, k);
	tree_set((rt << 1) | 1, mid + 1, r, ml, mr, k);
	pushup(rt, l, r);
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);
	int n;
	cin >> n;
	init(n);

	for (int i = 1; i <= n; i++)
	{
		int x1, x2, y1, y2;
		cin >> x1 >> y1 >> x2 >> y2;
		if (x1 > x2) swap(x1, x2);
		if (y1 > y2) swap(y1, y2);
		rect_arr.emplace_back(x1, x2, y1, 1);
		rect_arr.emplace_back(x1, x2, y2, -1);
		x_arr.emplace_back(x1);
		x_arr.emplace_back(x2);
	}
	sort(rect_arr.begin() + 1, rect_arr.end());
	sort(x_arr.begin() + 1, x_arr.end());
	x_arr.erase(unique(x_arr.begin() + 1, x_arr.end()), x_arr.end());

	int len = init_tree();
	long long ans = 0;
	int pre_h = rect_arr[1].h;
	for (int i = 1; i <= 2 * n; i++)
	{
		if (pre_h != rect_arr[i].h)
		{
			ans += (long long)tree_arr[1].n_count * (rect_arr[i].h - pre_h);
			pre_h = rect_arr[i].h;
		}
		tree_set(1, 1, len, rect_arr[i].l, rect_arr[i].r - 1, rect_arr[i].vis);
	}
	cout << ans << '\n';

	return 0;
}