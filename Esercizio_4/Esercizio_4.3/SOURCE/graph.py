import pandas as pd 
import matplotlib.pyplot as plt

import numpy as np

filename = "../OUTPUT/pofv.dat"

# leggi la prima riga
with open(filename, "r") as f:
    first_line = f.readline()

# estrai il valore
binsize = float(first_line.split()[-1])

data = pd.read_csv("../OUTPUT/pofv.dat", sep=r"\s+", header=1)

last_blk = max(data["#"])
mask = data["#"] == last_blk
x = np.arange(len(data["AVE_POFV:"][mask]))*binsize

plt.plot(x, data["AVE_POFV:"][mask])
plt.show()