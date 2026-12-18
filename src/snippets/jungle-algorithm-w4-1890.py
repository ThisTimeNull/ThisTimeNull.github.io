# 백준 1890 : 점프
import sys
input = sys.stdin.readline

n = int(input().strip())
board = [list(map(int, input().strip().split())) for _ in range(n)]
dp = [[0] * n for _ in range(n)]

dp[0][0] = 1
for i in range(n):
    for j in range(n):
        # 끝에 도달했거나 이동할 수 없는 경우는 패스
        if dp[i][j] == 0 or (i == n - 1 and j == n - 1):
            continue
        
        jump = board[i][j]
        if i + jump < n:
            dp[i + jump][j] += dp[i][j]
        if j + jump < n:
            dp[i][j + jump] += dp[i][j]
            
print(dp[n - 1][n - 1])