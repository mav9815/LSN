import matplotlib.pyplot as plt
import numpy as np

# Carica il file a 2 colonne
# Colonna 0: Media progressiva
# Colonna 1: Incertezza (Errore)
data = np.loadtxt("Dati.txt")

ave1 = data[:, 0]
err1 = data[:, 1]
ave2 = data[:, 2]
err2 = data[:, 3]

# Creiamo l'asse x (il numero del blocco) basandoci sulla lunghezza dei dati
n = np.arange(1, len(ave1) + 1)

plt.figure(figsize=(10, 6))

# Disegna i dati
plt.errorbar(n, ave1, yerr=err1, color='blue', fmt='o', markersize=2, label='Stima Buffon')
plt.errorbar(n, ave2, yerr=err2, color='orange', fmt='o', markersize=2, label='Stima Buffon')


# Formattazione
plt.xlabel('Numero di blocchi')
plt.ylabel('Stima di $\pi$')
plt.grid(True)
plt.legend()

plt.show()