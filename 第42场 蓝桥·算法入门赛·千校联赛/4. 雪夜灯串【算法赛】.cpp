/*
问题描述
冬天黑得早，小蓝想在窗边挂一串灯。挂灯之前，他先在电脑上排好每盏灯的位置和亮灭状态。

小蓝有两个字符串 S 和 T，长度分别为 n 和 m。两个字符串都用 1 表示亮灯，用 0 表示灭灯。
S 记录初始灯串从左到右的亮灭状态。小蓝要把灯串加长 m 次，每次在两串灯之间放一盏灯。第 i 次放的这盏灯是亮是灭，由 T 的第 i 个字符 Ti 决定。

每次加长前，小蓝先复制当前灯串的图样，再把副本里的亮灯改成灭灯、灭灯改成亮灯。第 i 次加长后的灯串由三部分组成。

左边是加长前的灯串。
中间是按 Ti 设置亮灭的一盏灯。
右边是亮灭互换后的副本。
拼好的整串灯用来做下一次加长。现在请你计算，完成 m 次加长后，最长的一段连续亮灯有多少盏。

输入格式
第一行包含两个整数 n 和 m（1≤n≤10^4，0≤m≤40），分别表示字符串 S 和 T 的长度。

第二行包含一个长度为 n、只含 0 和 1 的字符串 S，表示灯串最初的样子。

当 m>0 时，第三行包含一个长度为 m、只含 0 和 1 的字符串 T，依次表示每次加在中间的灯的状态。当 m=0 时，输入到第二行结束。

输出格式
输出一个整数，表示最终灯串中最长的连续亮灯段的长度。所有灯都灭时，输出 0。

样例输入
4 2
0000
01

样例输出
10

样例说明
最初的灯串是 0000，两次加在中间的灯分别是 0 和 1。每次加长后的图样如下。

次数	左边		中间	右边	拼好的灯串
1		0000		0		1111	000001111
2		000001111	1	111110000	0000011111111110000
最后，左边末尾的 4 盏亮灯、中间的 1 盏亮灯和右边开头的 5 盏亮灯连成一段。这是最长的一段连续亮灯，共 10 盏。*/
#include <stdio.h>
#include <stdlib.h>

// 定义状态结构体，存储字符串的关键统计信息
typedef struct {
    long long len;                        // 字符串长度
    long long max1, pref1, suff1;         // 连续1的最大长度、前缀1长度、后缀1长度
    long long max0, pref0, suff0;         // 连续0的最大长度、前缀0长度、后缀0长度
} State;

// 合并两个状态 A 和 B
State merge(State a, State b) {
    State res;
    res.len = a.len + b.len;
    
    // 计算合并后的前缀 1 长度
    res.pref1 = a.pref1;
    if (a.pref1 == a.len) { // 如果 A 全为 1，则前缀延伸至 B 的前缀
        res.pref1 = a.len + b.pref1;
    }
    
    // 计算合并后的后缀 1 长度
    res.suff1 = b.suff1;
    if (b.suff1 == b.len) { // 如果 B 全为 1，则后缀延伸至 A 的后缀
        res.suff1 = b.len + a.suff1;
    }
    
    // 计算合并后的最大连续 1 长度
    res.max1 = a.max1 > b.max1 ? a.max1 : b.max1;
    if (a.suff1 + b.pref1 > res.max1) { // 跨越边界的连续 1
        res.max1 = a.suff1 + b.pref1;
    }
    
    // ---- 以同样的逻辑计算关于 0 的信息 ----
    res.pref0 = a.pref0;
    if (a.pref0 == a.len) {
        res.pref0 = a.len + b.pref0;
    }
    
    res.suff0 = b.suff0;
    if (b.suff0 == b.len) {
        res.suff0 = b.len + a.suff0;
    }
    
    res.max0 = a.max0 > b.max0 ? a.max0 : b.max0;
    if (a.suff0 + b.pref0 > res.max0) {
        res.max0 = a.suff0 + b.pref0;
    }
    
    return res;
}

// 翻转一个状态（0变1，1变0）
State flip(State a) {
    State res = a;
    // 交换 0 和 1 的对应信息即可
    res.max1 = a.max0; res.pref1 = a.pref0; res.suff1 = a.suff0;
    res.max0 = a.max1; res.pref0 = a.pref1; res.suff0 = a.suff1;
    return res;
}

// 将单个字符转化为状态
State get_state(char c) {
    State res;
    res.len = 1;
    if (c == '1') {
        res.max1 = res.pref1 = res.suff1 = 1;
        res.max0 = res.pref0 = res.suff0 = 0;
    } else {
        res.max1 = res.pref1 = res.suff1 = 0;
        res.max0 = res.pref0 = res.suff0 = 1;
    }
    return res;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    char S[10005];
    scanf("%s", S);

    // 初始化初始灯串 S 的状态
    State cur;
    cur.len = 0;
    cur.max1 = cur.pref1 = cur.suff1 = 0;
    cur.max0 = cur.pref0 = cur.suff0 = 0;
    
    for (int i = 0; i < n; i++) {
        cur = merge(cur, get_state(S[i]));
    }

    // 如果 m > 0，读取字符串 T 并进行 m 次扩展
    if (m > 0) {
        char T[50];
        scanf("%s", T);
        for (int i = 0; i < m; i++) {
            State mid = get_state(T[i]);   // 中间插入的灯
            State flipped = flip(cur);     // 副本翻转后的灯串
            // 新灯串 = 原灯串 + 中间灯 + 翻转副本
            cur = merge(merge(cur, mid), flipped);
        }
    }

    // 输出最终字符串的最长连续亮灯数
    printf("%lld\n", cur.max1);

    return 0;
}
