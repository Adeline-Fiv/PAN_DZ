import csv
from pathlib import Path

import matplotlib.pyplot as plt
from matplotlib.ticker import MultipleLocator

folder = Path(__file__).resolve().parent
blue, orange = "#125B89", "#C64F1B"
ink, gray = "#182F42", "#476073"


def read(name):
    with open(folder / name, encoding="utf-8-sig", newline="") as file:
        return list(csv.DictReader(file))


def column(rows, key):
    return [float(r[key]) for r in rows]


def number(x, digits=0):
    return f"{float(x):,.{digits}f}".replace(",", " ").replace(".", ",")


routes = [read("time.csv"), read("fuel.csv")]
totals = read("summary.csv")
titles = ["Минимум времени", "Минимум топлива"]
styles = [dict(color=blue, lw=2.2), dict(color=orange, lw=1.9, ls=(0, (5, 2.5)))]

plt.rcParams.update({
    "font.family": "DejaVu Sans", "font.size": 10, "pdf.fonttype": 42,
    "text.color": ink, "axes.labelcolor": ink, "axes.edgecolor": "#B6C5CE",
    "xtick.color": gray, "ytick.color": gray, "axes.axisbelow": True,
    "axes.spines.top": False, "axes.spines.right": False
})
fig = plt.figure(figsize=(16.54, 11.69))
grid = fig.add_gridspec(3, 3, left=.066, right=.97, bottom=.075, top=.84,
                        hspace=.63, wspace=.29, height_ratios=[1, 1, 1.15])
fig.text(.066, .934, "Траектория полёта Як-40", weight="bold", size=23)
fig.text(.066, .899, "Вариант № 13     •     Шаг набора 150 м     •     Шаг разгона 10 км/ч",
         size=12, color=gray)


def chart(place, title, x, y, xlabel, ylabel):
    ax = fig.add_subplot(place)
    for rows, style in zip(routes, styles):
        if y == "dt_s":
            rows = rows[1:]  # в стартовой точке ещё нет законченного шага
        ax.plot(column(rows, x), column(rows, y), **style)
    ax.set_title(title, loc="left", fontsize=13, weight="bold", pad=10)
    ax.set(xlabel=xlabel, ylabel=ylabel)
    ax.grid(color="#DDE6EB", linewidth=.75)
    ax.margins(x=.025, y=.09)
    return ax


# Фазовая траектория. Каждый маркер соответствует одной строке CSV.
ax = chart(grid[:2, :2], "Высота и скорость", "V_kmh", "H_m",
           "Скорость V, км/ч", "Высота H, м")
for rows, color, size in zip(routes, (blue, orange), (19, 7)):
    ax.scatter(column(rows, "V_kmh"), column(rows, "H_m"),
               s=size, facecolor=color, edgecolor="none", zorder=3)
ax.set(xlim=(250, 800), ylim=(0, 8350), xticks=range(270, 771, 50),
       yticks=range(500, 8001, 750))
ax.xaxis.set_minor_locator(MultipleLocator(10))
ax.set_yticks(range(500, 8001, 150), minor=True)
ax.grid(which="minor", color="#F1F4F6", linewidth=.5)
ax.tick_params(which="minor", length=0)
ax.text(1, 1.035, "Номера шагов даны в порядке легенды", transform=ax.transAxes,
        ha="right", fontsize=9, color=gray)

turns = [next(i for i, r in enumerate(path) if r["mode"] == "D") - 1 for path in routes]
crossings = [next(r for r in path if r["H_m"] == path[-1]["H_m"]) for path in routes]
rows = routes[0]
first = crossings[0]
ax.hlines(float(first["H_m"]), float(first["V_kmh"]), float(rows[-1]["V_kmh"]),
          color=gray, linestyle=":", linewidth=1.1)


def label(row, title, position, steps=None):
    h, v = float(row["H_m"]), float(row["V_kmh"])
    text = f"{title}\n{number(h)} м, {number(v)} км/ч"
    if steps:
        text += f"\nШаг {steps[0]} / {steps[1]}"
    ax.scatter(v, h, color=ink, s=50, zorder=4, edgecolor="white", linewidth=1)
    ax.annotate(text, xy=(v, h), xytext=position, fontsize=10, weight="bold",
                va="center", arrowprops=dict(arrowstyle="-", color=gray),
                bbox=dict(fc="white", ec="none", pad=1.8))


label(rows[0], "Старт", (259, 1750))
label(first, "При наборе", (430, 5350), [r["step"] for r in crossings])
label(rows[turns[0]], "Начало снижения", (615, 7840), turns)
label(rows[-1], "Финиш", (675, 5070), [r["steps"] for r in totals])

# Остальные графики строятся по тем же узлам.
chart(grid[0, 2], "Скорость по времени", "t_s", "V_kmh", "Время, с", "V, км/ч")
steps = chart(grid[1, 2], "Длительность шага", "step", "dt_s", "Номер шага", "Δt, с")
steps.axvspan(min(turns) + .5, max(turns) + .5, color="#DCE6EB", zorder=0)
steps.text(max(turns) + 2, 0.88, "Снижение", transform=steps.get_xaxis_transform(), color=gray)
chart(grid[2, 0], "Угол атаки", "t_s", "alpha_deg", "Время, с", "α, °")
chart(grid[2, 1], "Профиль полёта", "L_km", "H_m", "Дальность, км", "H, м")
chart(grid[2, 2], "Расход топлива", "L_km", "G_kg", "Дальность, км", "G, кг")

legend = [f"{title}     {r['steps']} шагов     {number(r['t_s'], 2)} с     {number(r['G_kg'], 2)} кг"
          for title, r in zip(titles, totals)]
fig.legend(ax.lines, legend, loc="upper right", bbox_to_anchor=(.978, .971),
           frameon=False, handlelength=3.0, labelspacing=.65, fontsize=12)
fig.savefig(folder / "graphs.png", dpi=180)
fig.savefig(folder / "graphs.pdf", metadata={"Title": "Як-40. Вариант 13"})
plt.close(fig)
