#include<iostream>
#include<algorithm> //使用sort函数
#include<vector>
using namespace std;
//检查在给定的跳跃能力下能否过河
bool canCross(int L, int m, vector<int> stones, int jumpAbility) {
    int n = stones.size();
    int currentPos = 0;
    int step = 0;
    int i = 0;
    while(i < n) {
        if (stones[i] - currentPos > jumpAbility) {
            return false;
        }
        //寻找在跳跃范围内，距离最远的石头
        while (i+1 < n && stones[i+1] - currentPos <= jumpAbility) {
            i++;
        }
        currentPos = stones[i++];
        step++;
    }

    return step <= m;
}
//寻找最小的跳跃能力
int find_min_jumpAbility(int L, int n, int m, vector<int> stones) {
    if (n == 0) {
        return L;
    }
    int left = 1, right = L;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (canCross(L, m, stones, mid)) {

            right = mid - 1;
        }
        else {
            left = mid + 1;
        }
    }
    return left;
}
int main() {
    int L, n, m;
    //处理多个用例
    while (cin >> L >> n >> m) {
        vector<int> stones(n);
        for (int i = 0; i < n; i++) {
            cin >> stones[i];
        }
        sort(stones.begin(), stones.end());
        stones.push_back(L);
        int result = find_min_jumpAbility(L, n, m, stones);
        cout << result << endl;
    }
    return 0;
}