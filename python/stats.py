
import sys
from typing import List, Dict

class StatisticsCalculator:
    def __init__(self, data: List[int]):
        if not data:
            raise ValueError("At least one integer must be provided.")
        self.data = data

    def mean(self) -> float:
        return sum(self.data) / len(self.data)

    def median(self) -> float:
        s = sorted(self.data)
        n = len(s)
        mid = n // 2
        if n % 2 == 0:
            return (s[mid - 1] + s[mid]) / 2.0
        else:
            return float(s[mid])

    def mode(self):
        freq: Dict[int, int] = {}
        for x in self.data:
            freq[x] = freq.get(x, 0) + 1
        max_count = max(freq.values())
        modes = sorted([k for k, v in freq.items() if v == max_count])
        return modes

def parse_cli() -> List[int]:
    if len(sys.argv) < 2:
        print(f"Usage: {sys.argv[0]} <int1> <int2> ...", file=sys.stderr)
        sys.exit(1)
    try:
        return [int(a) for a in sys.argv[1:]]
    except ValueError:
        print("All arguments must be integers.", file=sys.stderr)
        sys.exit(1)

def main():
    data = parse_cli()
    stats = StatisticsCalculator(data)
    print(f"Count: {len(data)}")
    print("Input:", " ".join(str(x) for x in data))
    print(f"Mean: {stats.mean():.2f}")
    print(f"Median: {stats.median():.2f}")
    print("Mode(s):", " ".join(str(x) for x in stats.mode()))

if __name__ == "__main__":
    main()
