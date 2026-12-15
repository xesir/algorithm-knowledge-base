#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
struct cow
{
	int w, x, d;
	bool operator< (const cow& t)
	{
		return this->x < t.x;
	}
};
vector<pair<int, int>> q;
vector<cow> cows;

void init(int n)
{
	cows.assign(n + 1, cow{});
	q.assign(n + 1, {});
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr); cout.tie(nullptr);
	int N, L;
	long long sum = 0;
	cin >> N >> L;
	init(N);
	for (int i = 1; i <= N; i++)
	{
		cin >> cows[i].w >> cows[i].x >> cows[i].d;
		sum += cows[i].w;
		if (cows[i].d > 0) q[i].first = L - cows[i].x;
		else q[i].first = cows[i].x;
		q[i].second = cows[i].d;
	}
	sort(q.begin() + 1, q.end());
	sort(cows.begin() + 1, cows.end());
	long long mid = (sum + 1) / 2;
	long long s_w = 0;
	int l = 1, r = N, idx = 1;
	while (s_w < mid)
	{
		if (q[idx].second == 1) s_w += cows[r--].w;
		else s_w += cows[l++].w;
		++idx;
	}
	int T = q[idx - 1].first;

	long long ans = 0;
	int j = 0,cnt = 0;
	int limit = 2 * T;
	for (int i = 1; i <= N; i++)
	{
		while (j < N && cows[j + 1].x - cows[i].x <= limit)
		{
			++j;
			if (cows[j].d == -1) ++cnt;
		}
		if (cows[i].d == 1) ans += cnt;
		else --cnt;
	}
	cout << ans << '\n';
	return 0;
}