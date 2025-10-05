#include<iostream>
#include<vector>
#include<sstream>
#include<algorithm>
using namespace std;
long long getMaxPage(vector<int>& pages);
long long getTotalPages(vector<int>& pages);
int countSegment(vector<int>& pages, long long limit);
bool canDivideWithLimit(vector<int>& pages, int k, long long limit);
long long findMinMaxSum(vector<int>& pages, int k);
void insertDivider(string& output, int position);
string formatOutput(vector<int>& pages, vector<int>& dividers);
vector<int> buildPartitionScheme(vector<int>& pages, int k, long long maxSum);
void solveTestCase();

/*
* 题目描述
	在复印书籍之前，需要将书籍分成几个部分由不同的抄写员来抄写。有  m  本书，编号为 
1, 2, \dots, m ，第  i  本书的页数为  p_i （正整数）。
	要将这些书分成  k  个连续的部分（ k \le m ），每个部分由一名抄写员抄写，每个抄写
员只能抄写连续的一系列书。复制工作同时进行，因此完成时间取决于拿到最多页数的抄写员。
	目标：最小化最大页数（即最小化每个抄写员页数的最大值）。
	如果有多种划分方法，要求前面的抄写员分配的页数尽量少（即尽量让前面的部分页数少，而不是让后面的部分页数少）。
*/
/**
* 处理单个测试用例的主要逻辑
* 
**/
//int main() {
//	int ncase;
//	cin >> ncase;
//	for (int i = 0; i < ncase; i++)
//	{
//		solveTestCase();
//	}
//	return 0;
//}
void solveTestCase() {
	int m, k;
	cin >> m >> k;
	vector<int> pages(m);
	for (int i = 0; i < m; i++) {
		cin >> pages[i];
	}
	//如果段数等于书籍数量
	if (k == m) {
		for (int i = 0; i < m; i++) {
			if (i > 0)cout << " /";
			cout << " " << pages[i];
		}
		cout << endl;
		return;
	}
	//二分搜索找到最小最大段和
	long long maxSum = findMinMaxSum(pages, k);
	//构造划分方案
	vector<int> dividers = buildPartitionScheme(pages, k, maxSum);
	//格式化输出
	string result = formatOutput(pages, dividers);
	cout << result << endl;
	
}
/*
* 使用二分搜索找到最小可能的最大段和
*/
long long findMinMaxSum(vector<int>& pages, int k) {
	long long low = getMaxPage(pages);
	long long high = getTotalPages(pages);
	while (low < high) {
		long long mid = low + (high - low) / 2;
		if (canDivideWithLimit(pages, k, mid)) {
			high = mid;
		}
		else {
			low = mid + 1;
		}
	}
	return low;
}
/*
* 检查给定页数限制小是否能将书籍分成不超过k段
*/
bool canDivideWithLimit(vector<int>& pages, int k, long long limit) {
	int segments = countSegment(pages, limit);
	return segments<=k;
}
/*
* 根据最优最大段和构造具体的划分方案
*/
vector<int> buildPartitionScheme(vector<int>& pages, int k, long long maxSum) {
	vector<int> dividers;
	long long currentSum = 0;
	int segments = 1;
	//从后往前贪心
	for (int i = pages.size() - 1; i >= 0; i--) 
	{
		if (i + 1 == k-segments) {
			if (i > 0) {
				dividers.push_back(i);
			}
			segments++;
			currentSum = pages[i];
			continue;
		}
		//如果加上当前书会超出限制，或者剩余书刚好够划分剩余段数，则划分
		if (currentSum + pages[i] > maxSum || i + 1 == maxSum) {
			dividers.push_back(i + 1);
			segments++;
			currentSum = pages[i];
		}
		else {
			currentSum += pages[i];
		}
		//如果已经到达k段，停止划分
		if (segments == k)break;
	}
	sort(dividers.begin(), dividers.end());
	return dividers;
  }
/*
* 获取单本书的最大页数
*/
long long getMaxPage(vector<int>& pages) {
	return *max_element(pages.begin(),pages.end());
}
/*
* 计算所有书籍的总页数
* 
*/
long long getTotalPages(vector<int>& pages) {
	long long sum = 0;
	for (int page : pages) 
	{
		sum += page;
	}
	return sum;;
}
/*
* 统计在给定限制下需要的最小段数
*/
int countSegment(vector<int>& pages, long long limit) {
	int segment = 1;
	long long currentSum = 0;
	for (int page : pages) {
		if (currentSum + page > limit) {
			segment++;
			currentSum = page;
		}else{
			currentSum += page;
		}
	}
	return segment;
}
/*
* 在划分位置插入分隔标记
*/
void insertDivider(string& output, int position) {
	size_t pos = 0;
	int count = 0;
	//找到第position个数字的位置
	while (pos < output.length() && count < position) {
		if (output[pos] == ' ') {
			count++;
		}
		pos++;
	}
	if (pos < output.length()) {
		output.insert(pos, " /");
	}
}
string formatOutput(vector<int>& pages, vector<int>& dividers) {
	stringstream ss;
	for (int i =0; i <pages.size(); i++)
	{
		if (i > 0)ss << " ";
		ss << pages[i];
	}
	string result = ss.str();
	//从后往前插入分隔符，避免位置计算错误
	for (int i = dividers.size()-1; i >= 0; i--)
	{
		insertDivider(result, dividers[i]);
	}return result;
}
