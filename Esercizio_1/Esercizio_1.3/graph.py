import matplotlib.pyplot as plt
import numpy as np

# Carica il file a 2 colonne
# Colonna 0: Media progressiva
# Colonna 1: Incertezza (Errore)
data = np.loadtxt("Dati.txt")

ave = data[:, 0]
err = data[:, 1]

# Creiamo l'asse x (il numero del blocco) basandoci sulla lunghezza dei dati
n = np.arange(1, len(ave) + 1)

plt.figure(figsize=(10, 6))

# Disegna i dati
plt.errorbar(n, ave, yerr=err, color='blue', fmt='o', markersize=2, label='Stima Buffon')

# LA RIGA ROSSA
plt.axhline(y=np.pi, color='red', linestyle='--', label='Valore vero ($\pi$)')

# Formattazione
plt.xlabel('Numero di blocchi')
plt.ylabel('Stima di $\pi$')
plt.grid(True)
plt.legend()

plt.show()