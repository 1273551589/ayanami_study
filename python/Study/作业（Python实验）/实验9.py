
from functools import lru_cache


def _validate_stair_count(n: int) -> None:
    if not isinstance(n, int) or isinstance(n, bool) or n < 1:
        raise ValueError("The stair count must be a positive integer.")


def climb_stairs_iterative(n: int) -> int:
    _validate_stair_count(n)
    first_three = (1, 2, 4)
    if n <= 3:
        return first_three[n - 1]

    first, second, third = first_three
    for _ in range(4, n + 1):
        first, second, third = second, third, first + second + third
    return third


def climb_stairs_recursive(n: int) -> int:
    _validate_stair_count(n)

    @lru_cache(maxsize=None)
    def count(current: int) -> int:
        if current == 1:
            return 1
        if current == 2:
            return 2
        if current == 3:
            return 4
        return count(current - 1) + count(current - 2) + count(current - 3)

    return count(n)


def main() -> None:
    stairs = 15
    print(f"楼梯级数：{stairs}")
    print(f"迭代法结果：{climb_stairs_iterative(stairs)}")
    print(f"递归法结果：{climb_stairs_recursive(stairs)}")


if __name__ == "__main__":
    main()

