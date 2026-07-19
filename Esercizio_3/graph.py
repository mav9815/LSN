import numpy as np
import matplotlib.pyplot as plt

# ===================== CARICAMENTO DATI =====================

data_dir = np.loadtxt("Dati.txt")
data_dis = np.loadtxt("Dati2.txt")

n_dir = data_dir[:, 0]
CallDir = data_dir[:, 1]
ErrCallDir = data_dir[:, 2]
PutDir = data_dir[:, 3]
ErrPutDir = data_dir[:, 4]

n_dis = data_dis[:, 0]
CallDis = data_dis[:, 1]
ErrCallDis = data_dis[:, 2]
PutDis = data_dis[:, 3]
ErrPutDis = data_dis[:, 4]

# ===================== VALORI TEORICI =====================

Call_teo = 14.975790778311286   # <-- inserisci
Put_teo  = 5.4595325819072364   # <-- inserisci

# ===================== GRAFICI =====================

# -------- DIRECT --------
fig1, axs1 = plt.subplots(1, 2, figsize=(20, 10))

# Call Direct
axs1[0].errorbar(n_dir, CallDir, yerr=ErrCallDir, fmt='o', markersize=4, label='Simulazione')
axs1[0].hlines(Call_teo, xmin=n_dir[0], xmax=n_dir[-1], label='Teorico', color='r')
axs1[0].set_title('Call Option - Direct')
axs1[0].set_xlabel('Blocchi')
axs1[0].set_ylabel('Prezzo')
axs1[0].grid(True)
axs1[0].legend()

# Put Direct
axs1[1].errorbar(n_dir, PutDir, yerr=ErrPutDir, fmt='o', markersize=4, label='Simulazione')
axs1[1].hlines(Put_teo, xmin=n_dir[0], xmax=n_dir[-1], label='Teorico', color='r')
axs1[1].set_title('Put Option - Direct')
axs1[1].set_xlabel('Blocchi')
axs1[1].set_ylabel('Prezzo')
axs1[1].grid(True)
axs1[1].legend()

# -------- DISCRETE --------
fig2, axs2 = plt.subplots(1, 2, figsize=(20, 10))

# Call Discrete
axs2[0].errorbar(n_dis, CallDis, yerr=ErrCallDis, fmt='o', markersize=4, label='Simulazione')
axs2[0].hlines(Call_teo, xmin=n_dis[0], xmax=n_dis[-1], label='Teorico', color='r')
axs2[0].set_title('Call Option - Discrete')
axs2[0].set_xlabel('Blocchi')
axs2[0].set_ylabel('Prezzo')
axs2[0].grid(True)
axs2[0].legend()

# Put Discrete
axs2[1].errorbar(n_dis, PutDis, yerr=ErrPutDis, fmt='o', markersize=4, label='Simulazione')
axs2[1].hlines(Put_teo, xmin=n_dis[0], xmax=n_dis[-1], label='Teorico', color='r')
axs2[1].set_title('Put Option - Discrete')
axs2[1].set_xlabel('Blocchi')
axs2[1].set_ylabel('Prezzo')
axs2[1].grid(True)
axs2[1].legend()

# ===================== OUTPUT =====================

plt.tight_layout()
plt.show()