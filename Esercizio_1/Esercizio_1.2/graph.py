import numpy as np
import matplotlib.pyplot as plt

Ns = [1,2,10,100]

def plot_histogram(data, N, title, bins=50, xlim=None):
    plt.hist(data, bins=bins, density=True, range=xlim)
    plt.title(f"N={N}")
    plt.xlabel("x")
    plt.ylabel("Probabilità")

def plot_file_histograms(filename, title, xlim=None):
    data = np.loadtxt(filename)
    if data.ndim == 1:
        data = data.reshape(-1, 4)

    plt.figure(figsize=(10,8))
    for i in range(4):
        plt.subplot(2,2,i+1)
        plot_histogram(data[:,i], Ns[i], title, xlim=xlim)
    plt.suptitle(title)
    plt.tight_layout()

# esempio per Lorentziana: range limitato per visualizzare le code
plot_file_histograms("LorentzDice.txt", "Lorentziana", xlim=(-10,10))
plot_file_histograms("LinearDice.txt", "Uniforme")
plot_file_histograms("ExpDice.txt", "Esponenziale")
plt.show()