import numpy as np
import matplotlib.pyplot as plt


# ===================== CARICAMENTO DATI =====================

# Il file Dati.txt contiene:
# colonna 0 → numero di step (N)
# colonna 1 → sqrt(<r^2>)
# colonna 2 → errore statistico

data = np.loadtxt("Dati.txt")

steps = data[:, 0]       # Numero di step
r_mean = data[:, 1]      # Valore medio sqrt(<r^2>)
r_err = data[:, 2]       # Incertezza


# ===================== MODELLO TEORICO =====================

# Per un random walk:
# sqrt(<r^2>) ~ k * sqrt(N)

# Stima semplice di k usando l'ultimo punto
k_est = r_mean[-1] / np.sqrt(steps[-1])

# Curva teorica
r_theory = k_est * np.sqrt(steps)


# ===================== GRAFICO =====================

plt.figure(figsize=(10, 6))

# Dati simulati con barre d'errore
plt.errorbar(
    steps,
    r_mean,
    yerr=r_err,
    fmt='o',
    markersize=3,
    label='Random Walk 3D'
)

# Andamento teorico ~ sqrt(N)
plt.plot(
    steps,
    r_theory,
    '--',
    label=r'Fit $\sim k\sqrt{N}$'
)


# ===================== FORMATTAZIONE =====================

plt.xlabel('Numero di step')
plt.ylabel(r'$\sqrt{\langle r^2 \rangle}$')

plt.title('Random Walk 3D: comportamento diffusivo')

plt.grid(True)
plt.legend()


# ===================== OUTPUT =====================

plt.show()