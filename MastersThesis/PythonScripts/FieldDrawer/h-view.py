import matplotlib.pyplot as plt
import numpy as np
from matplotlib.patches import Rectangle
fig, ax = plt.subplots()
ax.set(xlim=(-500.0, 500.0), ylim=(-500.0, 500.0))
ax.set_aspect('equal')
ax.add_patch(Rectangle((-500, -500), 1000, 1000, color="#117c13"))
ax.plot([100.0, 300.0], [-100.0, -100.0], color="#A6A6A6", linestyle='--')
ax.plot([100.0, 300.0], [100.0, 100.0], color="#A6A6A6", linestyle='--')
ax.plot([100.0, 100.0], [-100.0, 100.0], color="#A6A6A6", linestyle='--')
ax.plot([300.0, 300.0], [-100.0, 100.0], color="#A6A6A6", linestyle='--')

angle = np.linspace( 0 , 2 * np.pi , 150 ) 
radius = 20.0
x = radius * np.cos( angle ) 
y = radius * np.sin( angle ) 
ax.plot(x, y, color='#f39c12')
ax.set_xlabel("x (м)")
ax.set_ylabel("y (м)")
plt.show()