---
id: ds-heap-leftist
title: '左偏树（可并堆）'
category: 数据结构
subcategory: 堆
subSubcategory: 
tags: ["左偏树", "可并堆", "堆", "并查集", "P3377"]
timeComplexity: 'O(log n)'
spaceComplexity: 'O(n)'
codePath: '数据结构\堆\左偏树\Untitled1.cpp'
level: C
---

## 算法原理

**一句话结论**：左偏树 = 「合并时递归只沿右路径走」+「用 $r_h[\text{左}] \ge r_h[\text{右}]$ 这个不变量保证右路径是 $O(\log n)$」；堆根归属交给带路径压缩的并查集；删除 = 标记 + 合并左右子树 + 并查集旧根指向新根。

**解决什么问题**。洛谷 P3377（可并堆模板）：初始 $n$ 个小根堆各含一个数，支持两种操作——合并两个元素所在的堆；输出某元素所在堆的堆顶并删除它。权值相同取编号较小者。$n, m \le 10^5$。

**为什么普通二叉堆不行**。二叉堆用「数组 + 完全二叉树」实现，插入、取堆顶、删堆顶都快，但**不支持高效合并**：朴素做法是把小堆拆开逐个插入大堆，每个元素一次 $O(\log n)$ 下沉，单次合并最坏 $O(n \log n)$。而 P3377 有 $m$ 次合并，直接超时。核心需求很明确：**让「合并两个堆」变成 $O(\log n)$ 的基本操作**，然后插入（= 与单点合并）、删除堆顶（= 合并左右子树）全部化归为合并。

**递归合并思路的推导**。设两堆根为 $x$、$y$，且 $x$ 更优（权值小，相等比编号）：

1. 新根一定是 $x$（合并后堆顶是最小值，没有悬念）。
2. 能不能把 $y$ 直接挂到 $x$ 下面？若 $x$ 的右孩子空着可以，但通常 $x$ 已有右子树 $R$——直接挂会丢掉 $R$，而 $R$ 是合法子树，不能丢。
3. 关键一步：$R$ 和 $y$ 都是合法堆，「把 $R$ 与 $y$ 合并」与「把 $x$ 与 $y$ 合并」是**同一类子问题**，递归下去即可：

```
merge(x, y):
    选 x 为新根
    x.right = merge(x.right, y)   // 与 x 原来的右子树 R 合并
```

**退化风险催生「左偏」不变量**。上面递归一路沿右孩子走，若不加约束，树可能退化成纯右链，单次合并走 $O(n)$ 步。因此需要维护一个量来压住右路径长度。候选的「树高」不合适——树高并不决定递归（递归沿右链走）的快慢，合并后维护成本也高；真正决定复杂度的是**右路径长**（从节点一直往右走到空节点的步数）。于是维护右路径长 $r_h$，并规定**左偏性质**：

$$r_h[\text{left}] \ge r_h[\text{right}]$$

即左孩子的右路径长不小于右孩子，右孩子永远是较短的一边，递归往右走就不会太深。

**一个必须记住的反例**：左偏性质**不保证树高是 $O(\log n)$。9 个节点排成纯左链（每节点只有左孩子）时，每节点右孩子为空、$r_h = 1$，完全满足左偏性质，是合法左偏树，但高度是 9。由此直接推出：**找堆根不能靠树上父指针爬（可能 $O(n)$），必须另开并查集并路径压缩**。

## 核心公式 / 状态定义与转移方程

### $r_h$（空路径长 / 右路径长）的定义

约定空节点 $r_h = 0$、叶子 $r_h = 1$：

```
r_h[空节点] = 0
r_h[叶子]   = 1
r_h[x]      = r_h[x.right] + 1
```

几何意义：$r_h[x]$ 是「从 $x$ 走到**最近空节点**的距离」。在左偏性质成立时，$r_h[x]$ 恰好等于右路径长（叶子两者都是 1；一般节点由归纳 `r_h[x] = r_h[r]+1` 与 `右路径长[x] = 1 + 右路径长[r]` 相等）。

### 左偏性质与纯左链反例

```
r_h[left] ≥ r_h[right]
```

纯左链（9 节点，每个节点只有左孩子）：

```
1
|
2
|
3
|
...
|
9
```

每个节点右孩子为空 → `r_h = r_h[0] + 1 = 1`；左孩子 `1 ≥ 0` 满足左偏性质 → 合法左偏树，但高度 9、右路径长只有 1。**左偏树高度可以 O(n)**，这就是并查集必须路径压缩的根本原因。

### merge 伪代码（返回根版本）

```
merge(a, b):
  若 a == 0: 返回 b
  若 b == 0: 返回 a
  若 b 更优(b < a): swap(a, b)          // a 成为更优根(val 小，相等比 id)
  a.right = merge(a.right, b)           // 递归合并右子树
  若 r_h[a.right] > r_h[a.left]:        // 严格大于才交换，相等不换
     swap(a.left, a.right)
  r_h[a] = r_h[a.right] + 1             // 必须最后更新
  返回 a
```

顺序不可颠倒：先递归 → 再交换 → 最后用**新的右孩子**更新 $r_h$。若先更新 $r_h$，会用到交换前的错误右孩子。

### 一次完整手算：依次合并 5、4、3

单点 5 和 4（权值 5 与 4，$r_h=1$）。`merge(5, 4)`：

1. $4 < 5$ → swap，$a=4, b=5$；
2. `a.right = merge(0, 5)` 返回 5 → `node[4].r = 5`；
3. 比较 `r_h[5]=1` vs `r_h[0]=0`，`1 > 0` → 交换：`node[4].l = 5, node[4].r = 0`；
4. `r_h[4] = r_h[0] + 1 = 1`。

结果 `4 左 5`。再 `merge(4, 3)`：$3<4$ → swap，`a=3,b=4`；`node[3].r = merge(0,4) = 4`；`r_h[4]=1 > r_h[0]=0` → 交换：`node[3].l = 4, node[3].r = 0`；`r_h[3]=1`。结果：

```
3
|
4
|
5        （纯左链 3 → 4 → 5）
```

容易误以为「3 会插到 4 的右节点上」，实际漏了「3 成为新根后，交换把旧树整体挂到 3 的左边」。递减权值依次合并单点，正是构造高树左偏树的合法操作序列。

### 并查集维护堆根

P3377 每次操作给的是**节点编号**，需先找到 x 所在堆的堆根。左偏树高度可 $O(n)$，树上爬行不可行，必须另开并查集 `root[x]` 存「x 所在堆的堆根」并路径压缩。

操作 1 完整流程（顺序不可换：先判删除 → 再判同堆 → 再合并）：

```
读入 x, y
若 del[x] || del[y]：跳过
fx = find_fa(x), fy = find_fa(y)
若 fx == fy：跳过
令较优者为新根 nr，另一个为 o
root[o] = nr；root[nr] = nr              // 并查集合并
merge(fx, fy)                            // 真正合并树结构
```

### 删除与插入

插入单点 x = `merge(堆根, x)`。删除堆顶：

```
若 del[x]：输出 -1                       // 先查 del[x]，不是 del[find_fa(x)]
r = find_fa(x)
输出 val[r]
del[r] = true
nr = merge(r.left, r.right)              // 左右子树合并成新堆
root[r] = nr；root[nr] = nr              // 旧根并查集指向新根
```

为什么必须判 `del[x]` 而不是 `del[find_fa(x)]`：旧根 r 被删后 `root[r]` 已指向新根 nr（活节点）。若操作 2 输入已删的 x 自己，`find_fa(x)` 会顺 root 链返回活着的 nr，`del[nr]` 为 false，会错误输出新根的值而不是 -1。所以先查 `del[x]`。

## 逐行代码解析

### 模块一：头文件与 node 结构体

```cpp
#include<iostream>
#include<vector>
using namespace std;
struct node
{
	int l,r,val,r_h,id;   // 左右孩子、权值、空路径长(右路径长)、编号
	node()
	{
		l = 0;
		r = 0;
		val = 0;
		r_h = 1;           // 叶子 r_h=1
		id = 0;
	}
	
	bool operator< (node& t)
	{
		if(this->val != t.val) return this->val < t.val;   // 值小优先
		else return this->id < t.id;                       // 相同比编号（P3377 规定）
	}
};
```

- `r_h` 的默认值 1 对应「叶子」，空节点 0 由 `init` 单独置 0。
- 比较器 `(val, id)` 是**全局唯一**的选根规则：外层选新根与 `unity` 内部选根必须用同一套，否则两边认定的根不一致。

### 模块二：全局变量

```cpp
vector<int> root;
vector<bool> del;
vector<node> node_arr;
```

- `root`：并查集，节点 → 所在堆的**堆根**（不是树上父亲）。
- `del`：节点是否已被删除。
- `node_arr`：左偏树节点，下标即编号，0 号是空节点。

### 模块三：init 初始化

```cpp
void init(int n)
{
	root.assign(n + 1,0);
	node_arr.assign(n + 10,{});
	node_arr[0].r_h = 0;
	del.assign(n + 1,false);
}
```

- `node_arr.assign(n + 10, {})` 会把每个节点默认构造成 `r_h = 1`（叶子），随后单独把空节点 0 的 `r_h` 置 0。
- 大小 `n + 10`：合并**不新建节点**，下标 1..n 加空节点 0 就够用。

### 模块四：find_fa 并查集（路径压缩）

```cpp
int find_fa(int idx)
{
	if(root[idx] != idx) root[idx] = find_fa(root[idx]);
	return root[idx];
}
```

- 标准路径压缩：查询时把路径上节点直接挂到根，均摊近似 $O(\alpha(n))$。
- 必须压缩的原因：并查集树（堆根之间的归属链）不受左偏树形状约束，递减权值依次合并可构造出高度 $O(n)$ 的链。

### 模块五：unity 合并（fa 副作用版）

```cpp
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
```

- 与「返回根」写法等价，但用 `fa` 参数 + 副作用把结果接回父节点的右孩子；`fa == -1` 表示最外层调用，不需要接回。
- 终止分支：一边为空，另一边直接接回父节点右孩子。
- 「分」：保证 `idx_a` 是更优根后，递归合并 `idx_a` 的右子树与 `idx_b`。
- 「合并」：恢复左偏性质——**严格大于才交换**（相等不换，交换是多余的）；最后用**新的右孩子**更新 `r_h`，顺序不可反。

### 模块六：top_pop 删除堆顶

```cpp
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
```

- **先处理空孩子再比较**：若直接比较 `node_arr[chi_r]` 与 `node_arr[chi_l]`，当一边为空时，空节点 0 的 `val=0, id=0` 会「胜出」，导致 `new_fa = 0`、左子树丢失。所以先判 `chi_r == 0 || chi_l == 0`，一个为空时取非零那个。
- 并查集：旧根指向新根、新根指向自己；原来 find 到旧根的那些节点，之后 find 会顺链走到新根，其他节点不用动。
- 左右子树再合并成新堆（最外层 `fa = -1`）。

### 模块七：main 主流程

```cpp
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
```

- `root[i] = i`：每个节点初始自成一个堆，并查集代表元是自己（路径压缩的前提）。
- 操作 1：先判删除 → 再判同堆 → 并查集把更优者设为新代表元（与 `unity` 内部选根规则一致）→ `unity(-1, ...)` 真正合并树结构。
- 操作 2：先查 `del[x]`（不是 `del[find_fa(x)]`），活着才 `top_pop(find_fa(x))`。
- 递归深度 = 右路径长 = $O(\log n)$，$n \le 10^5$ 不会爆栈。

## 复杂度分析

设 $N(k)$ 为「根 $r_h = k$ 的左偏树最少节点数」：

- $k = 1$：叶子，$N(1) = 1$。
- $k > 1$：根的右孩子 $r_h = k - 1$（因为 $r_h[\text{root}] = r_h[\text{right}] + 1$），左孩子 $r_h \ge k - 1$（左偏性质），两棵子树各自至少 $N(k-1)$ 个节点。

递推 $N(k) = 2N(k-1) + 1$，两边加 1 成等比：$N(k) + 1 = 2(N(k-1)+1)$，解得 $N(k) = 2^k - 1$。对 $n$ 个节点的左偏树，根 $r_h = k$ 满足 $n \ge 2^k - 1$，即 $k \le \log_2(n+1)$。merge 递归始终沿右路径走、右路径长 = $r_h$，于是：

- 合并 $O(\log n)$；插入（= 与单点合并）$O(\log n)$；删除堆顶（= 合并左右子树）$O(\log n)$。
- 查堆根 `find_fa` 近似 $O(\alpha(n))$（并查集路径压缩，与左偏树结构无关）。
- 空间 $O(n)$（节点数组 + 并查集 + 删除标记，合并过程不新建节点）。

## 适用场景

- **需要高效合并两个堆**的场景：P3377 这类「合并 + 最值删除」的流程题；可并堆（左偏树、斜堆、配对堆）就是为此设计的。
- **不需要合并时不要用它**：只有插入/取堆顶/删堆顶的场合，用普通二叉堆或 STL `priority_queue` 即可——数组实现更短、常数更小。
- 需要「按编号找到所在堆」时，搭配并查集（本模板的做法）；只需维护一个全局堆时不需并查集。

## 常见陷阱与注意事项

| # | 易错点 | 正确做法 | 原因 / 反例 |
|---|---|---|---|
| 1 | 混淆「右路径长」和「树高」 | `r_h` 只约束右路径 | 9 节点纯左链合法，`r_h=1` 但高度 9 |
| 2 | 以为左偏树自带平衡、并查集可不压缩 | 必须路径压缩 | 递减权值 5,4,3,2,1 依次合并可得纯左链，高度 O(n) |
| 3 | 相等时也交换左右孩子 | 严格 `>` 才交换 | 相等交换不破坏正确性，但多余；`>` 更简洁 |
| 4 | 先更新 `r_h` 再交换 | 先递归 → 再交换 → 最后 `r_h` | 先更新会用交换前错误右孩子 |
| 5 | 删除后判 `del[find_fa(x)]` | 判 `del[x]` | 已删节点 find 会顺 `root` 链返回活根，误判 |
| 6 | 删除时比较 `node_arr[0]` 与子节点 | 先处理空孩子再比较 | 空节点 `val=0,id=0` 会「胜出」→ `root[r]=0`、左子树丢失 |
| 7 | `r_h[0]` 定义不一致 | 统一空节点 0、叶子 1 | 边界不一致会让 `r_h[r]+1` 对叶子算错 |
| 8 | 外层选根与 `merge` 内部规则不同 | 抽成同一个 `operator<` 两处共用 | 外层认定的新根和实际返回根不一致 |
| 9 | 漏初始化 `root[i]=i` | 每个节点初始自成一堆 | find 路径压缩要求代表元初始是自己 |
| 10 | `node_arr` 开太小 | `n+10` | 空节点 0 + 下标 1..n，合并不新建节点所以够用 |

## 对比与扩展

- **返回根的 merge 写法**：把 `fa` 副作用版换成返回新根版，逻辑一一对应、更易读，还能省掉顶层「手动对比选根」：`int nr = merge(fx, fy); root[fx] = nr; root[fy] = nr; root[nr] = nr;`。两种写法等价，merge 版更推荐。
- **与二叉堆对比**：二叉堆基于完全二叉树数组，单点操作常数小但不支持高效合并；左偏树牺牲了完全性，换来 $O(\log n)$ 合并。没有合并需求时二叉堆更优。
- **斜堆（Skew Heap）**：可并堆家族的更简实现——不维护 $r_h$，合并时**无条件**交换左右孩子，摊还 $O(\log n)$，代码比左偏树短，但对单次操作的严格保证弱于左偏树。
- **可复用的套路**：「操作化归为合并」（插入 = 与单点合并、删除 = 合并左右子树）与「并查集管理堆根归属、旧根指向新根」的搭配，同样适用于其他可并堆实现。
