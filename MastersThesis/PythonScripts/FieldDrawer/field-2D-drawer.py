import matplotlib.pyplot as plt
import numpy as np
from matplotlib.patches import Rectangle

#          r0    r1          z0          z1
fields = [[0.0, 10_000.0,       0.0, 10_000.0],
          [0.0, 10_000.0,    -100.0,      0.0],
          [0.0, 10_000.0,    -500.0,   -100.0],
          [0.0, 10_000.0,   -1500.0,   -500.0],
          [0.0, 10_000.0, -10_000.0,  -1500.0]]

colors_field = ['#cfecf7',
                '#117c13',
                '#d4be90',
                '#76552b',
                '#402905']

fig, ax = plt.subplots()

for i in range(len(fields)):
    lr = fields[i][1] - fields[i][0]
    lz = fields[i][3] - fields[i][2]
    ax.add_patch(Rectangle((fields[i][0], fields[i][2]), lr, lz, color=colors_field[i]))
ax.add_patch(Rectangle((100, -400), 200, 200, color="#A6A6A6"))
ax.set(xlim=(0.0, 10_000.0), ylim=(-10_000.0, 10_000.0))
ax.set_xlabel("r (м)")
ax.set_ylabel("z (м)")
plt.show()

ax.add_patch(Rectangle((-500, -500), 1000, 1000, color="#117c13"))
ax.add_patch(Rectangle((100, -100), 200, 200, color="#A6A6A6"))
ax.set_xlabel("x (м)")
ax.set_ylabel("y (м)")
plt.show()