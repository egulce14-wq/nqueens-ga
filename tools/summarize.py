# Deney sonuclarinin ozeti.
# results/runs.csv ve results/generations.csv dosyalarini okur, ozet tabloyu
# ekrana basar, results/summary.csv ve results/convergence.csv dosyalarini yazar.
# Kullanim: python3 tools/summarize.py [sonuc_klasoru]
import csv
import statistics
import sys
from pathlib import Path

# Yakinsama tablosunda gosterilecek nesiller
GENERATIONS = [0, 1, 2, 5, 10, 20, 50, 100, 200, 500, 1000, 2000, 4000]


def read_csv(path):
    with open(path, newline="") as file:
        return list(csv.DictReader(file))


def write_csv(path, rows):
    with open(path, "w", newline="") as file:
        writer = csv.DictWriter(file, fieldnames=rows[0].keys(), lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


# Birinci ceyrek, ortanca, ucuncu ceyrek (Excel'deki QUARTILE.INC ile ayni yontem)
def quartiles(values):
    if not values:
        return "", "", ""       # deger yoksa bos birak, 0 yazma
    if len(values) == 1:
        return values[0], values[0], values[0]
    return statistics.quantiles(values, n=4, method="inclusive")


# Her tahta boyutu ve yontem icin bir satir
def summarize(runs):
    groups = {}
    for run in runs:
        groups.setdefault((int(run["n"]), run["config"]), []).append(run)

    rows = []
    for (n, method), group in sorted(groups.items()):
        solved = [run for run in group if run["solved"] == "1"]
        unsolved = [run for run in group if run["solved"] == "0"]

        # Degerlendirme sayisi yalnizca basarili calismalardan,
        # sure butun calismalardan, kalan cakisma basarisiz calismalardan hesaplanir
        evaluations = quartiles([int(run["evaluations"]) for run in solved])
        time = quartiles([float(run["elapsed_ms"]) for run in group])
        conflicts = [int(run["best_conflicts"]) for run in unsolved]

        rows.append({
            "n": n,
            "method": method,
            "runs": len(group),
            "solved": len(solved),
            "success_percent": 100 * len(solved) / len(group),
            "solved_evaluations_q1": evaluations[0],
            "solved_evaluations_median": evaluations[1],
            "solved_evaluations_q3": evaluations[2],
            "time_ms_q1": time[0],
            "time_ms_median": time[1],
            "time_ms_q3": time[2],
            "unsolved": len(unsolved),
            "unsolved_conflicts_min": min(conflicts) if conflicts else "",
            "unsolved_conflicts_median": statistics.median(conflicts) if conflicts else "",
            "unsolved_conflicts_max": max(conflicts) if conflicts else "",
        })
    return rows


# Secilen nesillerde en iyi cakisma sayisi. Erken biten calismalar 0 ile
# doldurulmaz: yalnizca o nesle ulasan calismalar sayilir (active_runs).
def convergence(generations):
    groups = {}
    for row in generations:
        generation = int(row["generation"])
        if generation in GENERATIONS:
            key = (int(row["n"]), row["config"], generation)
            groups.setdefault(key, []).append(int(row["best_conflicts"]))

    rows = []
    for (n, method, generation), best in sorted(groups.items()):
        q1, median, q3 = quartiles(best)
        rows.append({
            "n": n,
            "method": method,
            "generation": generation,
            "active_runs": len(best),
            "best_conflicts_mean": round(statistics.mean(best), 4),
            "best_conflicts_q1": q1,
            "best_conflicts_median": median,
            "best_conflicts_q3": q3,
        })
    return rows


def print_table(rows):
    print(" N  method  solved  evaluations, solved runs    time in ms, all runs       conflicts, unsolved")
    print("                    median [Q1 - Q3]            median [Q1 - Q3]           median [min - max]")
    for row in rows:
        evaluations = conflicts = "-"
        if row["solved"] > 0:
            evaluations = "{:.0f} [{:.0f} - {:.0f}]".format(
                row["solved_evaluations_median"], row["solved_evaluations_q1"], row["solved_evaluations_q3"])
        time = "{:.2f} [{:.2f} - {:.2f}]".format(row["time_ms_median"], row["time_ms_q1"], row["time_ms_q3"])
        if row["unsolved"] > 0:
            conflicts = "{:g} [{} - {}]".format(
                row["unsolved_conflicts_median"], row["unsolved_conflicts_min"], row["unsolved_conflicts_max"])
        print("{:2}  {:6}  {:2}/{}   {:26}  {:25}  {}".format(
            row["n"], row["method"], row["solved"], row["runs"], evaluations, time, conflicts))


def main():
    folder = Path(sys.argv[1] if len(sys.argv) > 1 else "results")
    summary = summarize(read_csv(folder / "runs.csv"))
    write_csv(folder / "summary.csv", summary)
    write_csv(folder / "convergence.csv", convergence(read_csv(folder / "generations.csv")))
    print_table(summary)


if __name__ == "__main__":
    main()
