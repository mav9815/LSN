#!/usr/bin/env python3
import os
import shutil
import subprocess
import numpy as np

# Parametri
T_start  = 2.0
T_end    = 0.5
T_step   = 0.1
SIM_TYPE = 3  # 2 = Metropolis, 3 = Gibbs

EXE        = "./simulator.exe"
INPUT_DAT  = "../INPUT/input.dat"
OUTPUT_DIR = "../OUTPUT"
ARCHIVE_DIR = f"../ARCHIVE/{'Gibbs' if SIM_TYPE == 3 else 'Metro'}"
CONFIG_OUT = "../OUTPUT/CONFIG/config.spin"
CONFIG_IN  = "../INPUT/CONFIG/config.spin"

temperatures = np.round(np.arange(T_start, T_end - T_step/2, -T_step), 2)

def update_input(key, value):
    """Sostituisce il valore di un parametro in input.dat"""
    with open(INPUT_DAT, "r") as f:
        lines = f.readlines()
    with open(INPUT_DAT, "w") as f:
        for line in lines:
            if line.strip().startswith(key):
                parts = line.split()
                parts[1] = str(value)
                f.write("    ".join(parts) + "\n")
            else:
                f.write(line)

def update_H(sim_type, H):
    lines = INPUT_DAT.read_text().splitlines(keepends=True)
    
    with INPUT_DAT.open("w") as f:
        for line in lines:
            if line.strip().startswith("SIMULATION_TYPE"):
                parts = line.split()
                parts[1] = str(sim_type)  # tipo simulazione
                parts[3] = str(H)         # campo magnetico
                f.write("    ".join(parts) + "\n")
            else:
                f.write(line)

def save_results(T):
    folder = os.path.join(ARCHIVE_DIR, f"T_{T:.2f}")
    if os.path.exists(folder):
        shutil.rmtree(folder)
    shutil.copytree(OUTPUT_DIR, folder)

def run_simulation(T, restart):
    print(f">>> Simulazione a T = {T:.2f}  (RESTART={restart})")
    update_input("TEMP",    f"{T:.2f}")
    update_input("RESTART", restart)
    if restart == 1:
        if not os.path.exists(CONFIG_OUT):
            print(f"ERRORE: {CONFIG_OUT} non trovato!")
            raise SystemExit(1)
        shutil.copy(CONFIG_OUT, CONFIG_IN)
        print(f"Copiato {CONFIG_OUT} -> {CONFIG_IN}")
    result = subprocess.run([EXE])
    if result.returncode != 0:
        print(f"ERRORE: simulazione fallita a T = {T:.2f}")
        raise SystemExit(1)
    save_results(T)
    print(f"<<< T = {T:.2f} completata\n")

if __name__ == "__main__":
    update_input("SIMULATION_TYPE", SIM_TYPE)
    print(f"Metodo: {'Gibbs' if SIM_TYPE == 3 else 'Metropolis'}")
    print(f"Archivio: {ARCHIVE_DIR}\n")
    for i, T in enumerate(temperatures):
        restart = 0 if i == 0 else 1
        run_simulation(T, restart)
    print("Tutte le simulazioni completate.")
    