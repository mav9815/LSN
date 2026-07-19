import matplotlib.pyplot as plt
import numpy as np

L = 100

averages = np.zeros(L)
sigmas = np.zeros(L)

with open("Dati.txt", "r") as file:
    for k, line in enumerate(file.readlines()):
        averages[k], sigmas[k] = line.split(" ")

plt.errorbar(np.arange(L), averages-1/12, sigmas)
plt.xlabel('#throws')
plt.ylabel('<r>-1/12')
plt.grid(True)
plt.show()