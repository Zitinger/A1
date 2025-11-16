import csv
import math
import matplotlib.pyplot as plt

N_vals = []
S_wide = []
err_wide = []
S_narrow = []
err_narrow = []

with open("data/results.csv", newline="", encoding="utf-16") as f:
    reader = csv.DictReader(f, delimiter=";")
    for row in reader:
        N_vals.append(int(row["N"]))
        S_wide.append(float(row["S_wide"]))
        err_wide.append(float(row["rel_error_wide"]))
        S_narrow.append(float(row["S_narrow"]))
        err_narrow.append(float(row["rel_error_narrow"]))

pi = math.acos(-1.0)
S_exact = 0.25 * pi + 1.25 * math.asin(0.8) - 1.0


plt.figure()
plt.plot(N_vals, S_wide, label="Широкий прямоугольник")
plt.plot(N_vals, S_narrow, label="Узкий прямоугольник")
plt.axhline(S_exact, linestyle="--", label="Точная площадь")

plt.xlabel("N (число случайных точек)")
plt.ylabel("Оценка площади пересечения")
plt.title("Оценка площади пересечения трёх окружностей методом Монте-Карло")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("data/area_vs_N.png", dpi=200)


plt.figure()
plt.plot(N_vals, err_wide, label="Широкий прямоугольник")
plt.plot(N_vals, err_narrow, label="Узкий прямоугольник")

plt.xlabel("N (число случайных точек)")
plt.ylabel("Относительная ошибка")
plt.title("Относительная ошибка оценки площади в зависимости от N")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("data/rel_error_vs_N.png", dpi=200)

