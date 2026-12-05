import random
import sys

def generate_test(
    N=20,
    Q=20,
    weight_min=-10**9,
    weight_max=10**9,
    seed=None
):
    if seed is not None:
        random.seed(seed)

    print(N, Q)

    # 가중치
    A = [random.randint(weight_min, weight_max) for _ in range(N)]
    print(*A)

    # 트리 생성 (랜덤 부모 연결)
    for i in range(2, N + 1):
        p = random.randint(1, i - 1)
        print(p, i)

    # 쿼리 생성
    for _ in range(Q):
        if random.random() < 0.55:
            i = random.randint(2, N)
            print(1, i)
        else:
            i = random.randint(1, N)
            print(2, i)


if __name__ == "__main__":
    generate_test(
        N=int(sys.argv[1]) if len(sys.argv) > 1 else 20,
        Q=int(sys.argv[2]) if len(sys.argv) > 2 else 20,
        seed=42
    )