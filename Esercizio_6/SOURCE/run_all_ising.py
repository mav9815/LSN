#!/usr/bin/env python3
import shutil
import subprocess
import numpy as np
from pathlib import Path

# Parametri
T_start   = 2.0
T_end     = 0.5
T_step    = 0.1
SIM_TYPES = [2, 3]
H_VALUES  = [0.0, 0.02]

SIM_NAMES = {2: "Metro", 3: "Gibbs"}

EXE = "./simulator.exe"
INPUT_DAT   = Path("../INPUT/input.dat")
PROP_DAT    = Path("../INPUT/properties.dat")
PROP_TEMPLATE   = Path("../INPUT/prop_template.dat")
OUTPUT_DIR  = Path("../OUTPUT")
ARCHIVE_DIR = Path("../ARCHIVE")
CONFIG_OUT  = Path("../OUTPUT/CONFIG/config.spin")
CONFIG_IN   = Path("../INPUT/CONFIG/config.spin")

temperatures = np.round(np.arange(T_start, T_end - T_step/2, -T_step), 2)

def update_input(key, value):
    lines = INPUT_DAT.read_text().splitlines(keepends=True)
    with INPUT_DAT.open("w") as f:
        for line in lines:
            if line.strip().startswith(key):
                parts = line.split()
                parts[1] = str(value)
                f.write("    ".join(parts) + "\n")
            else:
                f.write(line)

def update_H(H):
    lines = INPUT_DAT.read_text().splitlines(keepends=True)
    
    with INPUT_DAT.open("w") as f:
        for line in lines:
            if line.strip().startswith("SIMULATION_TYPE"):
                parts = line.split()
                parts[3] = str(H)         # campo magnetico
                f.write("    ".join(parts) + "\n")
            else:
                f.write(line)

def update_prop(H):
    lines = PROP_TEMPLATE.read_text().splitlines()
    with PROP_DAT.open("w") as f:
        in_properties = True
        for line in lines:
            if in_properties:
                if line.startswith("ENDPROPERTIES"):
                    in_properties = False
                    f.write(line + "\n")
                    continue
                if H != 0.:
                    if (line.startswith("TOTAL_ENERGY") or
                        line.startswith("SPECIFIC_HEAT") or
                        line.startswith("SUSCEPTIBILITY")):
                        continue
                f.write(line + "\n")
            else:
                f.write(line + "\n")


def save_results(dest):
    if dest.exists():
        shutil.rmtree(dest)
    shutil.copytree(OUTPUT_DIR, dest)

def run_simulation(T, restart):
    print(f"  >>> T = {T:.2f}  (RESTART={restart})")
    update_input("TEMP",    f"{T:.2f}")
    update_input("RESTART", restart)
    if restart == 1:
        if not CONFIG_OUT.exists():
            raise FileNotFoundError(f"ERRORE: {CONFIG_OUT} non trovato!")
        shutil.copy(CONFIG_OUT, CONFIG_IN)
    result = subprocess.run([EXE])
    if result.returncode != 0:
        raise RuntimeError(f"ERRORE: simulazione fallita a T = {T:.2f}")

if __name__ == "__main__":
    for sim_type in SIM_TYPES:
        for H in H_VALUES:
            for item in OUTPUT_DIR.iterdir():
                if item.is_file():
                    item.unlink()
            print(f"\n{'='*40}")
            print(f"Metodo: {SIM_NAMES[sim_type]}  |  H = {H}")
            print(f"{'='*40}")
            update_input("SIMULATION_TYPE", sim_type)
            update_H(H)
            update_prop(H)
            for i, T in enumerate(temperatures):
                run_simulation(T, restart=0 if i == 0 else 1)
                dest = ARCHIVE_DIR / SIM_NAMES[sim_type] / f"H_{H:.2f}" / f"T_{T:.2f}"
                save_results(dest)
                print(f"  <<< salvato in {dest}\n")
    print("Tutte le simulazioni completate.")