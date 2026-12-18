# 백준 14916 : 거스름돈
import sys
input = sys.stdin.readline

n = int(input().strip())
result = 0

# 우선 5원으로 최대한 거슬러 주기
result += n // 5
n %= 5

# 5원으로 안 나누어 떨어지는 경우 : 2원으로 나누어 떨어지도록 만들어나가기
while n % 2 != 0:
    result -= 1
    
    # 근데 동전 개수가 음수로 가면 안됨
    if result < 0:
        print(-1)
        exit()
    n += 5

# 이제 2원으로 나누어 떨어지는지 확인
if n % 2 == 0:
    result += n // 2
    print(result)
else:
    print(-1)