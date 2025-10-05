#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
	//取相鄰落點的距離
	vector<int> findStoneGap(vector<int> stones,int L,int N) {
		vector<int> output(N + 1);
		output[0] = stones[0];
		for (int i = 1; i < N; i++) {
			output[i] = stones[i] - stones[i - 1];
		}
		output[N] = L - stones[N - 1];
		return output;

	}
	//對於某個限制判斷是否符合條件
	bool candivide(vector<int> stonesInterval, int M, int limit) {
		int count = 0;
		long long current = 0;

		for (int i = 0; i < stonesInterval.size(); i++) {
			current += stonesInterval[i];
			if (current > limit) {
				count++;
				current = stonesInterval[i];
				// 如果单个间隔就超过跳跃能力，不可能完成
				if (current > limit) return false;
			}
		}
		if (current > 0) {
			count++;
		}
		return count <= M;
	}
	//二分查找最適合的值
	int binaryFindAbility(vector<int> stonesInterval, int low, int high, int M) {

		while (low <= high) {
			int mid = (low + high) / 2;
			if (candivide(stonesInterval, M, mid)) {
				high = mid - 1;
			}
			else {
				low = mid + 1;
			}
		}
		return low;
	}
//int main(){
//		int L, N, M;
//		//依次輸入河寬，石头个数，最多能跳次数
//		cin >> L >> N >> M;
//		vector<int> stones(N);//依次輸入坐標
//		for (int i = 0; i < N; i++) {
//				cin >> stones[i];
//		}
//		sort(stones.begin(), stones.end());
//		vector<int> stonesGap = findStoneGap(stones,L,N);
//		int ans= binaryFindAbility(stonesGap, 0, L, M);
//		cout << ans;
//		return 0;
//	}
