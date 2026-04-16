import matplotlib.pyplot as plt
from matplotlib.patches import Circle
import numpy as np

POINT_RADIUS = 0.05
fig, ax = plt.subplots()

pnt_set1 = [(0.5, 1.0), 
            (2.58, 0.98), 
            (0.56, 2.65), 
            (2.8, 3.11)]

pnt_set1_as_str = [f"{tup[0]:2} {tup[1]:2}" for tup in pnt_set1]

pnt_set_target = [(1.0, 1.5), 
                  (2.5, 1.5), 
                  (1.0, 2.5), 
                  (2.5, 2.5)]

coeffs = [0.5]

deltas = []

if len(pnt_set1) == len(pnt_set_target):
    deltas = [(pnt_set_target[i][0] - pnt_set1[i][0], pnt_set_target[i][1] - pnt_set1[i][1]) 
              for i in range(len(pnt_set_target))]

#deltas1 = [(pnt_set_target[0][0] - pnt_set1[0][0], pnt_set_target[0][1] - pnt_set1[0][1]),
#          (pnt_set_target[1][0] - pnt_set1[1][0], pnt_set_target[1][1] - pnt_set1[1][1]),
#          (pnt_set_target[2][0] - pnt_set1[2][0], pnt_set_target[2][1] - pnt_set1[2][1]),
#          (pnt_set_target[3][0] - pnt_set1[3][0], pnt_set_target[3][1] - pnt_set1[3][1])]

for pnt in pnt_set1:
    ax.scatter(pnt[0], pnt[1], color='black')
    ax.add_patch(Circle(pnt, radius=POINT_RADIUS, color='black', fill=False))

for coeff in coeffs:
    for (p1, delta) in zip(pnt_set1, deltas):
        ax.scatter(p1[0] + coeff * delta[0], p1[1] + coeff * delta[1], color='grey')
        ax.add_patch(Circle((p1[0] + coeff * delta[0], p1[1] + coeff * delta[1]), radius=POINT_RADIUS, color='grey', fill=False, linestyle='--'))

#for pnt in pnt_set2:
#    ax.scatter(pnt[0], pnt[1], color='grey')
#    circle_set2.append(Circle(pnt, radius=POINT_RADIUS, color='grey', fill=False))

for pnt in pnt_set_target:
    ax.scatter(pnt[0], pnt[1], color='blue')
    ax.add_patch(Circle(pnt, radius=POINT_RADIUS, color='blue', fill=False))

for coeff in coeffs:
    ax.plot([pnt_set1[0][0] + coeff * deltas[0][0], pnt_set1[1][0] + coeff * deltas[1][0]], 
            [pnt_set1[0][1] + coeff * deltas[0][1], pnt_set1[1][1] + coeff * deltas[1][1]], color='grey', linestyle='--')
    ax.plot([pnt_set1[0][0] + coeff * deltas[0][0], pnt_set1[2][0] + coeff * deltas[2][0]], 
            [pnt_set1[0][1] + coeff * deltas[0][1], pnt_set1[2][1] + coeff * deltas[2][1]], color='grey', linestyle='--')
    ax.plot([pnt_set1[1][0] + coeff * deltas[1][0], pnt_set1[3][0] + coeff * deltas[3][0]], 
            [pnt_set1[1][1] + coeff * deltas[1][1], pnt_set1[3][1] + coeff * deltas[3][1]], color='grey', linestyle='--')
    ax.plot([pnt_set1[2][0] + coeff * deltas[2][0], pnt_set1[3][0] + coeff * deltas[3][0]], 
            [pnt_set1[2][1] + coeff * deltas[2][1], pnt_set1[3][1] + coeff * deltas[3][1]], color='grey', linestyle='--')


ax.plot([pnt_set1[0][0], pnt_set1[1][0]], 
        [pnt_set1[0][1], pnt_set1[1][1]], color='black')
ax.plot([pnt_set1[0][0], pnt_set1[2][0]], 
        [pnt_set1[0][1], pnt_set1[2][1]], color='black')
ax.plot([pnt_set1[1][0], pnt_set1[3][0]], 
        [pnt_set1[1][1], pnt_set1[3][1]], color='black')
ax.plot([pnt_set1[2][0], pnt_set1[3][0]], 
        [pnt_set1[2][1], pnt_set1[3][1]], color='black')

ax.plot([pnt_set_target[0][0], pnt_set_target[1][0]], 
        [pnt_set_target[0][1], pnt_set_target[1][1]], color='blue', linestyle='--')
ax.plot([pnt_set_target[0][0], pnt_set_target[2][0]], 
        [pnt_set_target[0][1], pnt_set_target[2][1]], color='blue', linestyle='--')
ax.plot([pnt_set_target[1][0], pnt_set_target[3][0]], 
        [pnt_set_target[1][1], pnt_set_target[3][1]], color='blue', linestyle='--')
ax.plot([pnt_set_target[2][0], pnt_set_target[3][0]], 
        [pnt_set_target[2][1], pnt_set_target[3][1]], color='blue', linestyle='--')


for i in range(0, len(pnt_set1)):
    for j in range(i + 1, len(pnt_set1)):
        print (pnt_set1[i], pnt_set1[j], ((pnt_set1[i][0] - pnt_set1[j][0])**2 + (pnt_set1[i][1] - pnt_set1[j][1])**2) ** 0.5)

plt.show()


data = []
for i in range(len(pnt_set1)):
    data.append([])
    for j in range(len(pnt_set1)):
        data[i].append(((pnt_set1[i][0] - pnt_set1[j][0])**2 + (pnt_set1[i][1] - pnt_set1[j][1])**2) ** 0.5)

fig1, ax1 = plt.subplots()
ax1.imshow(data, cmap='viridis')
ax1.set_xticks(range(len(pnt_set1_as_str)), labels=pnt_set1_as_str,
              rotation=45, ha="right", rotation_mode="anchor")
ax1.set_yticks(range(len(pnt_set1_as_str)), labels=pnt_set1_as_str)

for i in range(len(pnt_set1)):
    for j in range(len(pnt_set1)):
        text = ax1.text(j, i, str(f"{data[i][j]:.3e}"),
                       ha="center", va="center", color="w")
plt.show()