#include <iostream>
using namespace std;

int main() {
    int m, n;
    cout << "请输入行数 m: ";
    cin >> m;
    cout << "请输入列数 n: ";
    cin >> n;

    int grid[100][100];
    cout << "请输入m*n的表格：" << endl;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    int dp[100][100];

    dp[0][0] = grid[0][0];

    for (int i = 1; i < m; i++) {
        dp[i][0] = dp[i - 1][0] + grid[i][0];
    }

    for (int j = 1; j < n; j++) {
        dp[0][j] = dp[0][j - 1] + grid[0][j];
    }

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            int fromUp = dp[i - 1][j];
            int fromLeft = dp[i][j - 1];

            if (fromUp < fromLeft) {
                dp[i][j] = grid[i][j] + fromUp;
            } else {
                dp[i][j] = grid[i][j] + fromLeft;
            }
        }
    }

    cout << "最小路径和为: " << dp[m - 1][n - 1] << endl;

    int pathX[200];
    int pathY[200];
    int step = 0;

    int i = m - 1, j = n - 1;

    while (i >0 || j >0) {
        pathX[step] = i;
        pathY[step] = j;
        step++;

        if (i == 0) {
            j--;
        } else if (j == 0) {
            i--;
        } else {
            if (dp[i - 1][j] < dp[i][j - 1]) {
                i--;
            } else {
                j--;
            }
        }
    }

    pathX[step] = 0;
    pathY[step] = 0;
    step++;

    cout << "最短路径为: ";
    for (int k = step - 1; k >= 0; k--) {
        cout << "(" << pathX[k] << "," << pathY[k] << ")";
        if (k != 0) cout << " -> ";
    }

    return 0;
}
