
from random import Random


def legal_maximum(pile_size: int) -> int:
    if not isinstance(pile_size, int) or isinstance(pile_size, bool):
        raise ValueError("The pile size must be an integer.")
    if pile_size <= 1:
        raise ValueError("No normal move exists when the pile has one item.")
    return pile_size // 2


def smart_computer_take(pile_size: int, rng: Random | None = None) -> int:
    maximum = legal_maximum(pile_size)
    exponent = 1
    while 2**exponent - 1 < pile_size:
        target = 2**exponent - 1
        take = pile_size - target
        if 1 <= take <= maximum:
            return take
        exponent += 1

    random_source = rng if rng is not None else Random()
    return random_source.randint(1, maximum)


def _read_human_take(pile_size: int) -> int:
    maximum = legal_maximum(pile_size)
    while True:
        try:
            take = int(input(f"请输入取走的数量（1-{maximum}）："))
            if not 1 <= take <= maximum:
                raise ValueError
            return take
        except ValueError:
            print(f"输入无效，请输入 1-{maximum} 之间的整数。")


def play_game(initial_size: int | None = None, rng: Random | None = None) -> str:
    random_source = rng if rng is not None else Random()
    pile_size = initial_size if initial_size is not None else random_source.randint(1, 100)
    if not isinstance(pile_size, int) or isinstance(pile_size, bool) or pile_size < 1:
        raise ValueError("The initial pile size must be a positive integer.")

    print(f"初始物品数量：{pile_size}")
    if pile_size == 1:
        print("你只能拿走最后一个物品，因此你输了。")
        return "computer"

    while True:
        print(f"\n当前剩余 {pile_size} 个物品，轮到你。")
        human_take = _read_human_take(pile_size)
        pile_size -= human_take
        print(f"你取走了 {human_take} 个，还剩 {pile_size} 个。")
        if pile_size == 1:
            print("电脑只能拿走最后一个物品，电脑输，你赢！")
            return "human"

        computer_take = smart_computer_take(pile_size, random_source)
        pile_size -= computer_take
        print(f"电脑取走了 {computer_take} 个，还剩 {pile_size} 个。")
        if pile_size == 1:
            print("你只能拿走最后一个物品，你输，电脑赢。")
            return "computer"


def main() -> None:
    while True:
        play_game()
        again = input("是否再玩一次？(y/n)：").strip().lower()
        if again != "y":
            break


if __name__ == "__main__":
    main()

