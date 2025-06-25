import matplotlib.pyplot as plt
import numpy as np
from PIL import Image
import os

POINTS_PATH = "Points.txt"
SOLUTIONS_PATH = "Solutions\Solution"
OUTPUT_PATH = "Images\Solution"

points = []
q = []
max_q = 0.0

def read_points():    
    with open(POINTS_PATH, 'r') as file:
        first_line = file.readline().strip()
        points_amount = int(first_line.split()[-1])
        next(file)
        for line in file:
            line = line.strip()
            if line:
                r, z = map(float, line.split())
                points.append((r, z))

def read_solutions():
    global max_q
    for i in range(1, 61):
        q_i = []
        p = SOLUTIONS_PATH + str(i) + ".txt"
        with open(p, 'r') as file:
            for line in file:
                line = line.strip()
                if line:
                    try:
                        weight = float(line)
                        q_i.append(weight)
                    except ValueError:
                        print(f"Предупреждение: не удалось преобразовать строку '{line}' в float")
        if max(q_i) > max_q: max_q = max(q_i)
        q.append(q_i)

def plot_solution(points, weights, sample_fraction=0.1):
    unique_r, unique_z = [], []
    for point in points:
        if point[0] not in unique_r: unique_r.append(point[0])
        if point[1] not in unique_z: unique_z.append(point[1])
    for i in range(60):
        R, Z = np.meshgrid(unique_r, unique_z)
        q_a = []
        plt.figure(figsize=(5.0  * (len(unique_r) / len(unique_z)), 5.0))
        for ii in range(len(unique_z)):
            q_a.append(q[i][len(unique_r) * ii : len(unique_r) * (ii + 1)])
        W = q_a
        cnt = plt.contourf(R, Z, W, 40, cmap = 'cividis')
        cbar = plt.colorbar(cnt)
        cbar.set_label('|E| В/м')
        plt.xlabel('r(м)')
        plt.ylabel('z(м)')
        plt.savefig(OUTPUT_PATH + str(i+1) + ".png", dpi=300, facecolor='white')
        plt.clf()

def make_gif():
    images = [img for img in os.listdir('Images\\') if img.endswith(('.png', '.jpg'))]
    frames = [Image.open(os.path.join('Images\\', img)) for img in images]
    frames[0].save(
        'Images\gif.gif',
        format='GIF',
        append_images=frames[1:],
        save_all=True,
        duration=200, loop=0)

read_points()
read_solutions()
plot_solution(points, q)
make_gif()
