
from dataclasses import dataclass
from collections.abc import Iterable, Sequence


@dataclass(frozen=True)
class ScoreResult:
    highest: float
    lowest: float
    final_score: float


def _validated_scores(scores: Iterable[float]) -> list[float]:
    values = [float(score) for score in scores]
    if len(values) <= 2:
        raise ValueError("At least three judges are required.")
    if any(not 0 <= score <= 100 for score in values):
        raise ValueError("Every score must be between 0 and 100.")
    return values


def calculate_with_list(scores: Iterable[float]) -> ScoreResult:
    values = _validated_scores(scores)
    highest = max(values)
    values.remove(highest)
    lowest = min(values)
    values.remove(lowest)
    final_score = round(sum(values) / len(values), 2)
    return ScoreResult(highest, lowest, final_score)


def calculate_constant_space(scores: Sequence[float]) -> ScoreResult:
    if not isinstance(scores, Sequence):
        raise TypeError("Constant-space calculation requires a sequence.")
    if len(scores) <= 2:
        raise ValueError("At least three judges are required.")

    total = 0.0
    highest = float(scores[0])
    lowest = float(scores[0])

    for raw_score in scores:
        score = float(raw_score)
        if not 0 <= score <= 100:
            raise ValueError("Every score must be between 0 and 100.")
        total += score
        if score > highest:
            highest = score
        if score < lowest:
            lowest = score

    final_score = round((total - highest - lowest) / (len(scores) - 2), 2)
    return ScoreResult(highest, lowest, final_score)


def _read_judge_count() -> int:
    while True:
        try:
            count = int(input("请输入评委人数（大于 2 的整数）："))
            if count <= 2:
                raise ValueError
            return count
        except ValueError:
            print("输入无效，评委人数必须是大于 2 的整数。")


def _read_score(index: int) -> float:
    while True:
        try:
            score = float(input(f"请输入第 {index} 个评委的分数（0-100）："))
            if not 0 <= score <= 100:
                raise ValueError
            return score
        except ValueError:
            print("输入无效，分数必须是 0-100 之间的实数。")


def main() -> None:
    judge_count = _read_judge_count()
    scores = [_read_score(index) for index in range(1, judge_count + 1)]

    list_result = calculate_with_list(scores)
    optimized_result = calculate_constant_space(scores)
    print(f"去掉一个最高分：{list_result.highest:g}")
    print(f"去掉一个最低分：{list_result.lowest:g}")
    print(f"列表法最终得分：{list_result.final_score:.2f}")
    print(f"常量空间法最终得分：{optimized_result.final_score:.2f}")


if __name__ == "__main__":
    main()
