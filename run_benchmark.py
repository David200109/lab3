import random
import statistics
import subprocess
from pathlib import Path

import matplotlib.pyplot as plt


def measure(numbers, repeats):
    line = " ".join(map(str, numbers)) + "\n"
    result = subprocess.run(
        [str(Path("lab3.exe").resolve()), "--benchmark"],
        input=line * (2 * repeats), text=True, capture_output=True, check=True
    )
    selection = []
    quick = []
    for row in result.stdout.splitlines():
        first, second = row.split()
        selection.append(float(first))
        quick.append(float(second))
    return statistics.median(selection), statistics.median(quick)


def plot(ax, sizes, times, title):
    selection, quick = zip(*times)
    ax.plot(sizes, selection, "o-", label="Прямой выбор · O(n²)")
    ax.plot(sizes, quick, "s-", label="Хоар · в среднем O(n log n)")
    ax.set_title(title)
    ax.set_xlabel("Количество чисел")
    ax.set_ylabel("Время, мс")
    ax.grid(alpha=0.3)
    ax.legend()


big_sizes = [500, 1000, 2000, 3000, 4000, 5000]
small_sizes = [5, 10, 15, 20, 30, 40, 50, 70, 100, 150, 200]
big_times = []
for n in big_sizes:
    with open(f"array_{n}.txt", encoding="utf-8") as file:
        numbers = list(map(int, file.read().split()))
    big_times.append(measure(numbers, 5))

random.seed(42)
small_times = []
for n in small_sizes:
    numbers = [random.randint(-1000, 1000) for i in range(n)]
    small_times.append(measure(numbers, 51))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))
plot(ax1, big_sizes, big_times, "Большие очереди (500–5000)")
plot(ax2, small_sizes, small_times, "Малые очереди (5–200)")
plt.tight_layout(rect=(0, 0.1, 1, 1))
fig.text(0.5, 0.04, "Прямой выбор каждый раз ищет минимум во всём остатке очереди. "
         "Хоар делит очередь опорным значением и сортирует части отдельно.",
         ha="center", fontsize=10)
plt.savefig("graph.png", dpi=150)
plt.show()
