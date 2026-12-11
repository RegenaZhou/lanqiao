/*
问题描述
寒潮来了，小蓝打开三台暖风机。打开暖风机的时刻记为第 0 小时。

三台暖风机分别每隔 a、b、c 小时自动重启一次。第一台会在第 a、2a、3a 小时重启，第二台和第三台也按各自的间隔重启。

从第 1 小时到第 n 小时，有多少个时刻恰好两台暖风机同时重启？

输入格式
输入一行四个整数 n、a、b、c（1≤n≤10^12，1≤a,b,c≤10^5）。其中 n 是统计到的最后一个小时，a、b、c 分别是三台暖风机的重启间隔，单位为小时。

输出格式
输出一个整数，表示恰好两台暖风机同时重启的时刻数。

样例输入
12 2 3 4

样例输出
3

说明
第 4、8 小时，第一台和第三台同时重启。第 6 小时，第一台和第二台同时重启。第 12 小时三台都重启，因此符合条件的时刻只有 3 个。*/
#include <iostream>
#include <numeric>
using namespace std;
using ll = long long;
int main()
{
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	ll n, a, b, c, num1, num2, num3, num4, ans;
	cin >> n >> a >> b >> c;
	num1 = a * b / __gcd(a, b), num2 = a * c / __gcd(a, c), num3 = b * c / __gcd(b, c);
	num4 = num1 * c / __gcd(num1, c);
	ans = n / num1 + n / num2 + n / num3 - 3 * (n / num4);
	cout << ans << '\n';
	return 0;
}