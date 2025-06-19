import numpy as np
import matplotlib.pyplot as plt

immutable_r = [0.001, 56569.0]
immutable_r_k = [(250, 1.0726)]

immutable_z = [-25000.0, -1500.0,       -500.0,        -100.0,          0.0,        25000.0]
immutable_z_k = [(53, 0.9425),   (15, 0.9661),  (20, 0.8849),   (25, 1.0),  (70, 1.095)]

r, z = [], []

for i in range(len(immutable_r_k)):
    n = immutable_r_k[i][0]
    k = immutable_r_k[i][1]
    r0_i = immutable_r[i]
    r1_i = immutable_r[i + 1]

    delimeter = 0.0
    for ii in range(n):
        delimeter += pow(k, ii)
        
    deltX = (r1_i - r0_i) / delimeter

    summary = 0.0
    for ii in range(n):
        r.append(r0_i + deltX * summary)
        summary += pow(k, ii)
    r.append(immutable_r[-1])


for i in range(len(immutable_z_k)):
    n = immutable_z_k[i][0]
    k = immutable_z_k[i][1]
    z0_i = immutable_z[i]
    z1_i = immutable_z[i + 1]

    delimeter = 0.0
    for ii in range(n):
        delimeter += pow(k, ii)
        
    deltZ = (z1_i - z0_i) / delimeter

    summary = 0.0
    for ii in range(n):
        z.append(z0_i + deltZ * summary)
        summary += pow(k, ii)
    z.append(immutable_z[-1])


for r_i in r: plt.plot([r_i, r_i], [immutable_z[0], immutable_z[-1]], color='black', linewidth=0.2)
for z_i in z: plt.plot([immutable_r[0], immutable_r[-1]], [z_i, z_i], color='black', linewidth=0.2)

#plt.plot([[immutable_r[0], immutable_r[-1]], [    0.0,      0.0]], color='black')
#plt.plot([[immutable_r[0], immutable_r[-1]], [ -100.0,   -100.0]], color='black')
#plt.plot([[immutable_r[0], immutable_r[-1]], [ -500.0,   -500.0]], color='black')
#plt.plot([[immutable_r[0], immutable_r[-1]], [-1500.0,  -1500.0]], color='black')

plt.show()