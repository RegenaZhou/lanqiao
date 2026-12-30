/*
问题描述
圣诞节到了，蓝桥广场上有一条礼物传送带，从左到右依次放着 n 个礼物盒，编号为 1,2,…,n，其中第 i 个礼物盒的惊喜值为 ai。

小蓝和小桥要从传送带上拿走一些礼物盒，规则如下：

小蓝拿走恰好 p 个礼物盒，小桥拿走恰好 q 个礼物盒。
每个礼物盒最多被一个人拿走。
小蓝拿走的每一个礼物盒的编号，都必须小于小桥拿走的每一个礼物盒的编号。
拿礼物的得分定义为：
得分=(小蓝拿走的礼物盒的惊喜值之和)−(小桥拿走的礼物盒的惊喜值之和)
请你帮他们选择拿取方案，使得分最大，并输出这个最大得分。

输入格式
第一行包含三个整数 n,p,q(1≤p,q, p+q≤n≤3×10^5)，分别表示礼物盒的数量、小蓝需要拿走的个数和小桥需要拿走的个数。

第二行包含 n 个整数 a1,a2,…,an(1≤ai≤10^9)，依次表示各个礼物盒的惊喜值。

输出格式
输出一个整数，表示最大得分。

样例输入
5 2 2
5 1 4 2 3

样例输出
4

样例说明
共有 5 个礼物盒，小蓝和小桥各拿 2 个，恰有 1 个礼物盒留在传送带上。

最优方案是：小蓝拿走第 1,3 个礼物盒，惊喜值之和为 5+4=9；小桥拿走第 4,5 个礼物盒，惊喜值之和为 2+3=5；第 2 个礼物盒留下。得分为 9−5=4。*/
#include <iostream>
#include <vector>
#include <queue>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);

    int n, p, q;
    cin >> n >> p >> q;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    const ll INF = (ll)4e18;
    vector<ll> pre(n + 2, 0), suf(n + 3, 0);

    priority_queue<ll, vector<ll>, greater<ll>> small;
    ll sum = 0;
    for (int i = 1; i <= n; i++) {
        small.push(a[i]);
        sum += a[i];
        if ((int)small.size() > p) {
            sum -= small.top();
            small.pop();
        }
        pre[i] = sum;
    }

    priority_queue<ll> big;
    sum = 0;
    for (int i = n; i >= 1; i--) {
        big.push(a[i]);
        sum += a[i];
        if ((int)big.size() > q) {
            sum -= big.top();
            big.pop();
        }
        suf[i] = sum;
    }

    ll ans = -INF;
    for (int t = p; t <= n - q; t++) {
        ans = max(ans, pre[t] - suf[t + 1]);
    }

    cout << ans << '\n';
    return 0;
}
