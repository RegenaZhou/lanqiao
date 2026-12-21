/*
问题描述
寒冬来袭，蓝桥学院发放了一批保暖围巾。放学后， n 名同学在操场上排成一排，从左到右依次编号为 1∼n，第 i 名同学围着颜色为 ci 的围巾。颜色用正整数表示，不同同学的围巾颜色可能相同。

为了让队伍看起来更整齐，小蓝想了一个办法：每次选定一段连续的同学 [l,r]（1≤l≤r≤n），让这一段的所有人都换成队首同学 l 此刻围巾的颜色，段外的同学不受影响。

小蓝可以重复这样的操作任意多次，也可以不操作。请你算一算，最终总共可能出现多少种不同的围巾颜色排列？只要有一名同学的围巾颜色不同，就算不同的排列。最开始的排列也要计入。

答案可能很大，请输出答案对 998244353 取模后的结果。

输入格式
第一行包含一个整数 n（1≤n≤5000），表示同学的人数。

第二行包含 n 个整数 c1,c2,…,cn（1≤ci≤10^9），表示每名同学围巾的初始颜色。

输出格式
输出一行一个整数，表示不同排列的数量对 998244353 取模后的结果。

样例输入
3
1 2 3

样例输出
5

样例说明
初始排列为 (1,2,3)。小蓝最终能得到的排列恰好有以下 5 种：

最终排列	得到方式
(1,2,3)	不进行任何操作
(1,1,3)	选择 [1,2]，第 2 人换成第 1 人的颜色 1
(1,2,2)	选择 [2,3]，第 3 人换成第 2 人的颜色 2
(1,1,1)	选择 [1,3]，所有人都换成第 1 人的颜色 1
(1,1,2)	先选择 [2,3] 得到 (1,2,2)，再选择 [1,2] 得到 (1,1,2)*/
#include <stdio.h>
#include <stdlib.h>

#define MOD 998244353
#define MAXN 5005

int c[MAXN];        /* 颜色（离散化之后） */
int prv[MAXN];      /* 上一个同色位置，0 表示没有 */
long long g[MAXN];  /* g[j]：当前长度下，最后一段颜色来源于位置 j 的合法前缀数 */
long long p[MAXN];  /* p[j] = g[1] + ... + g[j] */
long long ng[MAXN];

typedef struct {
    int v, pos;
} Node;
Node a[MAXN];

static int cmp_node(const void *x, const void *y)
{
    const Node *u = (const Node *)x;
    const Node *w = (const Node *)y;
    if (u->v != w->v) return (u->v < w->v) ? -1 : 1;
    if (u->pos != w->pos) return (u->pos < w->pos) ? -1 : 1;
    return 0;
}

int main(void)
{
    int n, i, j, r;
    int last[MAXN];

    if (scanf("%d", &n) != 1) return 0;
    for (i = 1; i <= n; i++) {
        scanf("%d", &c[i]);
        a[i].v = c[i];
        a[i].pos = i;
    }

    /* 颜色 1e9，按 (颜色, 下标) 排序后重新编号，last[] 才能开 O(n) */
    qsort(a + 1, (size_t)n, sizeof(Node), cmp_node);
    r = 0;
    for (i = 1; i <= n; i++) {
        if (i == 1 || a[i].v != a[i - 1].v) r++;
        c[a[i].pos] = r;
    }

    for (i = 0; i <= r; i++) last[i] = 0;
    for (i = 1; i <= n; i++) {
        prv[i] = last[c[i]];
        last[c[i]] = i;
    }

    g[1] = 1;
    p[0] = 0;
    p[1] = 1;
    for (i = 1; i < n; i++) {
        for (j = 1; j <= i + 1; j++) {
            long long v = p[j - 1] - p[prv[j]];  /* 换色到 j */
            if (j <= i) v += g[j];               /* 同色延续 */
            v %= MOD;
            if (v < 0) v += MOD;
            ng[j] = v;
        }
        for (j = 1; j <= i + 1; j++) {
            g[j] = ng[j];
            p[j] = (p[j - 1] + g[j]) % MOD;
        }
    }

    printf("%lld\n", p[n]);
    return 0;
}
