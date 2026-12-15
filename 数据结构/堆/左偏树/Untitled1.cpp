#include<iostream>
#include<vector>
using namespace std;
struct node
{
	int l,r,val,r_h,id;
	node()
	{
		l = 0;
		r = 0;
		val = 0;
		r_h = 1;
		id = 0;
	}
	
	bool operator< (node& t)
	{
		if(this->val != t.val) return this->val < t.val;
		else return this->id < t.id;
	}
};

vector<int> root;
vector<bool> del;
vector<node> node_arr;
void init(int n)
{
	root.assign(n + 1,0);
	node_arr.assign(n + 10,{});
	node_arr[0].r_h = 0;
	del.assign(n + 1,false);
}

int find_fa(int idx)
{
	if(root[idx] != idx) root[idx] = find_fa(root[idx]);
	return root[idx];
}

void unity(int fa,int idx_a,int idx_b)
{
	
	//终止
	if(idx_a == 0)
	{
		if(fa != -1) node_arr[fa].r = idx_b;
		return;
	}
	else if(idx_b == 0)
	{
		if(fa != -1) node_arr[fa].r = idx_a;
		return;
	}
	
	//分
	if(node_arr[idx_b] < node_arr[idx_a]) swap(idx_a,idx_b);
	if(fa != -1) node_arr[fa].r = idx_a;
	unity(idx_a , node_arr[idx_a].r , idx_b);
	
	//合并
	if(node_arr[node_arr[idx_a].r].r_h > node_arr[node_arr[idx_a].l].r_h)
	{
		int tmp_idx = node_arr[idx_a].l;
		node_arr[idx_a].l = node_arr[idx_a].r;
		node_arr[idx_a].r = tmp_idx;
	}
	node_arr[idx_a].r_h = node_arr[node_arr[idx_a].r].r_h + 1;
}

int top_pop(int fa_top)
{
	del[fa_top] = true;
	int chi_l = node_arr[fa_top].l;
	int chi_r = node_arr[fa_top].r;
	
	int new_fa = 0;
	if(chi_r == 0 || chi_l == 0) new_fa = chi_l + chi_r;
	else if(node_arr[chi_r] < node_arr[chi_l]) new_fa = chi_r;
	else new_fa = chi_l;
	root[fa_top] = new_fa;
	root[new_fa] = new_fa;
	
	
	unity(-1,chi_l,chi_r);
	return node_arr[fa_top].val;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);cout.tie(nullptr);
	int n,m;
	cin >> n >> m;
	init(n);
	for(int i = 1;i <= n;i++)
	{
		int x;
		cin >> x;
		
		root[i] = i;
		node_arr[i].val = x;
		node_arr[i].id = i;
	}
	
	for(int i = 1;i <= m;i++)
	{
		int op;
		cin >> op;
		if(op == 1)
		{
			int x,y;
			cin >> x >> y;
			if(del[x] || del[y]) continue;
			int fa_x = find_fa(x);
			int fa_y = find_fa(y);
			if(fa_x == fa_y) continue;
			
			if(node_arr[fa_y] < node_arr[fa_x]) root[fa_x] = fa_y;
			else root[fa_y] = fa_x;
			unity(-1,fa_x,fa_y);
		}
		else
		{
			int x;
			cin >> x;
			if(del[x]) cout << -1 << '\n';
			else cout << top_pop(find_fa(x)) << '\n';
		}
	}
	
	return 0;
}