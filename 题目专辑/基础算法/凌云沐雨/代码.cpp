#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);cout.tie(nullptr);
	int n,k;
	cin >> n >> k;
	vector<int> idx(n + 1);
	for(int i = 1;i <= n;i++) idx[i] = i;
	for(int len = 2;len <= n;len++)
	{
		//询问
		cout << "? " << len;
		for(int i = 1;i <= len;i++) cout << ' ' << idx[i];
		cout << endl;
		
		//获取最后一个元素的位置（置换环的数量 = 最后一个元素的位置）
		int new_id;
		cin >> new_id;
		int tmp = idx[len];
		for(int i = len ;i > new_id;i--) idx[i] = idx[i - 1];
		idx[new_id] = tmp;
	}
	
	vector<int> ans(n + 1);
	for(int i = 1;i <= n;i++) ans[idx[i]] = i;
	cout << '!';
	for(int i = 1;i <= n;i++) cout << ' ' << ans[i];
	cout << endl;
}
