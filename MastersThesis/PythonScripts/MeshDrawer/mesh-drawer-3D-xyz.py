import numpy as np
import matplotlib.pyplot as plt

z_layers = [-25000.0, -1500.0, -500.0, -100.0, 0.0, 25000.0]


immutable_x = [-40000.0, 100.0, 300.0, 40000.0]
immutable_x_k = [(15, 0.625), (10, 1.0), (15, 1.6)]

immutable_y = [-40000.0, -100.0, 100.0, 40000.0]
immutable_y_k = [(15, 0.625), (10, 1.0), (15, 1.6)]

immutable_z = [-25000.0, -1500.0, -500.0, -150.0, -100.0, -50.0, 0.0, 25000.0]
immutable_z_k = [(9, 0.5917), (8, 0.9661), (7, 0.7272), (5, 1.0), (5, 1.0), (4, 1.15), (15, 1.575)]

x, y, z = [], [], []

for i in range(len(immutable_x_k)):
    n = immutable_x_k[i][0]
    k = immutable_x_k[i][1]
    x0_i = immutable_x[i]
    x1_i = immutable_x[i + 1]

    delimeter = 0.0
    for ii in range(n):
        delimeter += pow(k, ii)
        
    deltX = (x1_i - x0_i) / delimeter

    summary = 0.0
    for ii in range(n):
        x.append(x0_i + deltX * summary)
        summary += pow(k, ii)
    x.append(immutable_x[-1])


for i in range(len(immutable_y_k)):
    n = immutable_y_k[i][0]
    k = immutable_y_k[i][1]
    y0_i = immutable_y[i]
    y1_i = immutable_y[i + 1]

    delimeter = 0.0
    for ii in range(n):
        delimeter += pow(k, ii)
        
    deltY = (y1_i - y0_i) / delimeter

    summary = 0.0
    for ii in range(n):
        y.append(y0_i + deltY * summary)
        summary += pow(k, ii)
    y.append(immutable_y[-1])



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


for x_i in x: plt.plot([x_i, x_i], [immutable_z[0], immutable_z[-1]], color='black', linewidth=0.2)
for z_i in z: plt.plot([immutable_x[0], immutable_x[-1]], [z_i, z_i], color='black', linewidth=0.2)

for z_i in z_layers:
    if z_i != z_layers[0] and z_i != z_layers[-1]:
        plt.plot([immutable_x[0], immutable_x[-1]], [z_i, z_i], color='black')
        
plt.show()

for y_i in y: plt.plot([y_i, y_i], [immutable_z[0], immutable_z[-1]], color='black', linewidth=0.2)
for z_i in z: plt.plot([immutable_y[0], immutable_y[-1]], [z_i, z_i], color='black', linewidth=0.2)

for z_i in z_layers:
    if z_i != z_layers[0] and z_i != z_layers[-1]:
        plt.plot([immutable_x[0], immutable_x[-1]], [z_i, z_i], color='black')
        
plt.show()

for x_i in x: plt.plot([x_i, x_i], [immutable_y[0], immutable_y[-1]], color='black', linewidth=0.2)
for y_i in y: plt.plot([immutable_x[0], immutable_x[-1]], [y_i, y_i], color='black', linewidth=0.2)
    
plt.show()