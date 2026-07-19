import matplotlib.pyplot as plt
import numpy as np


chi2 = np.loadtxt("chi2.txt")   # legge i valori dal file

plt.hist(chi2, bins=20)         # 20 bin dell'istogramma
plt.xlabel(r'$\chi^2$')
plt.ylabel('counts')
plt.grid(True)

plt.show()