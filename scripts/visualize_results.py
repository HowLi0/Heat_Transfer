from __future__ import annotations

from pathlib import Path
import math

import matplotlib.pyplot as plt
import pandas as pd


ROOT = Path(__file__).resolve().parents[1]
RESULT_DIR = ROOT / "result"
PLOT_DIR = RESULT_DIR / "plots"


def ensure_output_dir() -> None:
    PLOT_DIR.mkdir(parents=True, exist_ok=True)


def style_plot() -> None:
    plt.rcParams.update(
        {
            "figure.dpi": 160,
            "savefig.dpi": 160,
            "font.size": 10,
            "axes.titlesize": 12,
            "axes.labelsize": 10,
            "legend.fontsize": 9,
            "xtick.labelsize": 9,
            "ytick.labelsize": 9,
        }
    )


def pick_temperature_column(frame: pd.DataFrame) -> str:
    for column in frame.columns:
        if column.lower() == "temperature":
            return column
    raise ValueError("No temperature column found.")


def has_temperature_column(frame: pd.DataFrame) -> bool:
    return any(column.lower() == "temperature" for column in frame.columns)


def plot_1d_csv(csv_path: Path, frame: pd.DataFrame) -> Path:
    temperature_column = pick_temperature_column(frame)
    x_column = "x" if "x" in frame.columns else frame.columns[0]

    figure, axis = plt.subplots(figsize=(7.2, 4.2))
    axis.plot(frame[x_column], frame[temperature_column], color="#0f766e", linewidth=2.0)
    axis.set_title(csv_path.stem)
    axis.set_xlabel("x")
    axis.set_ylabel("Temperature (K)")
    axis.grid(True, alpha=0.25)

    if "heat_flux" in frame.columns:
        heat_flux = frame["heat_flux"].iloc[0]
        axis.text(
            0.02,
            0.96,
            f"heat_flux = {heat_flux:.4g}",
            transform=axis.transAxes,
            va="top",
            ha="left",
            bbox={"boxstyle": "round,pad=0.3", "facecolor": "white", "alpha": 0.85},
        )

    if "total_resistance" in frame.columns:
        total_resistance = frame["total_resistance"].iloc[0]
        axis.text(
            0.02,
            0.88,
            f"R_total = {total_resistance:.4g}",
            transform=axis.transAxes,
            va="top",
            ha="left",
            bbox={"boxstyle": "round,pad=0.3", "facecolor": "white", "alpha": 0.85},
        )

    if "stability_ratio" in frame.columns:
        stability_ratio = frame["stability_ratio"].iloc[0]
        axis.text(
            0.02,
            0.80,
            f"r = {stability_ratio:.4g}",
            transform=axis.transAxes,
            va="top",
            ha="left",
            bbox={"boxstyle": "round,pad=0.3", "facecolor": "white", "alpha": 0.85},
        )

    if "surface_temperature" in frame.columns:
        surface_temperature = frame["surface_temperature"].iloc[0]
        axis.text(
            0.02,
            0.72,
            f"T_surface = {surface_temperature:.4g} K",
            transform=axis.transAxes,
            va="top",
            ha="left",
            bbox={"boxstyle": "round,pad=0.3", "facecolor": "white", "alpha": 0.85},
        )

    output_path = PLOT_DIR / f"{csv_path.stem}.png"
    figure.tight_layout()
    figure.savefig(output_path)
    plt.close(figure)
    return output_path


def plot_2d_csv(csv_path: Path, frame: pd.DataFrame) -> Path:
    if not {"x", "y", "temperature"}.issubset(frame.columns):
        raise ValueError("2D CSV must contain x, y, and temperature columns.")

    pivot = frame.pivot(index="y", columns="x", values="temperature")
    x_values = pivot.columns.to_numpy()
    y_values = pivot.index.to_numpy()

    figure, axis = plt.subplots(figsize=(6.5, 5.4))
    mesh = axis.pcolormesh(x_values, y_values, pivot.to_numpy(), shading="auto", cmap="inferno")
    colorbar = figure.colorbar(mesh, ax=axis)
    colorbar.set_label("Temperature (K)")
    axis.set_title(csv_path.stem)
    axis.set_xlabel("x")
    axis.set_ylabel("y")

    output_path = PLOT_DIR / f"{csv_path.stem}.png"
    figure.tight_layout()
    figure.savefig(output_path)
    plt.close(figure)
    return output_path


def summarize_case(csv_path: Path, frame: pd.DataFrame) -> str:
    temperature_column = pick_temperature_column(frame)
    minimum = float(frame[temperature_column].min())
    maximum = float(frame[temperature_column].max())
    return f"{csv_path.name}: Tmin={minimum:.3f} K, Tmax={maximum:.3f} K"


def main() -> None:
    ensure_output_dir()
    style_plot()

    csv_files = sorted(RESULT_DIR.glob("*.csv"))
    if not csv_files:
        print(f"No CSV files found under {RESULT_DIR}")
        return

    generated = []
    for csv_path in csv_files:
        frame = pd.read_csv(csv_path)
        if {"x", "y", "temperature"}.issubset(frame.columns):
            output_path = plot_2d_csv(csv_path, frame)
        elif has_temperature_column(frame):
            output_path = plot_1d_csv(csv_path, frame)
        else:
            print(f"Skip {csv_path.name}: no temperature column.")
            continue
        generated.append(output_path)
        print(summarize_case(csv_path, frame))

    print(f"\nSaved {len(generated)} figures to {PLOT_DIR}")


if __name__ == "__main__":
    main()