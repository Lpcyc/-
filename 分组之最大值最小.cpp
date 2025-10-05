#include<iostream>
#include<vector>
/*Poj3273
* 问题描述
	农场主约翰是一位惊人的会计奇才，他意识到他可能会耗尽经营农场的资金。
他已经计算并记录下了未来  N(1 \leq N \leq 100,000)  天里，他每天将要花
费的确切金额（记录在他的钱包和电子邮件中）。
	FJ 希望为一个由恰好  M(1 \leq M \leq N)  个被称作"fajomonths"的财务
周期序列制定预算。每个"fajomonth"包含一个或多个连续的日子。每一天都恰好
包含在一个"fajomonth"中。
	FJ 的目标是安排这些"fajomonths"，使得支出最高的那个"fajomonth"的支出
最小化，从而确定他的月度支出限额。
*/
using namespace std;
bool canDivide(int limt, vector<int> cost,int n) {
	int diveCost= 0;
	int count = 1;
	for (int daycost : cost) {
		if (diveCost + daycost <= limt) {
			diveCost += daycost;

		}
		else {
			diveCost = daycost;
			count++;
		}
	    if (count >n) {
			return false;
	    }
	}
		return true;
	}
	
	
int minDivid() {
	int low = 0;
	int high = 0;
	int m, n;
	cin >> m >> n;
	vector<int> nums(m);
	for (int i = 0; i < m; i++)
	{
		cin >> nums[i];
		low = max(nums[i], low);
		high += nums[i];
	}
	while (low <= high) {
		int mid = (low + high) / 2;
		if (canDivide(mid, nums, n)) {
			high = mid - 1;
		}
		else {
			low = mid + 1;
		}
	}
	
	return low;
}
//int main() {
//
//	return 0;
//}