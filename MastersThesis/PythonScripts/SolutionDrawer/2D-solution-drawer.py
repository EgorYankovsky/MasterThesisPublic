import matplotlib.pyplot as plt
import numpy as np
from PIL import Image
import os

POINTS_PATH = "Points.txt"
SOLUTIONS_PATH = "Solutions\Solution"
OUTPUT_PATH = "Images\Solution"

points = []
q = []

def read_points():    
    with open(POINTS_PATH, 'r') as file:
        # Читаем первую строку с количеством точек
        first_line = file.readline().strip()
        # Извлекаем количество точек (последнее число в строке)
        points_amount = int(first_line.split()[-1])
        
        # Пропускаем строку с заголовками <r_i> <z_i>
        next(file)
        
        # Читаем остальные строки с точками
        for line in file:
            line = line.strip()
            if line:  # Пропускаем пустые строки
                r, z = map(float, line.split())
                points.append((r, z))

def read_solutions():
    for i in range(1, 76):
        q_i = []
        p = SOLUTIONS_PATH + str(i) + ".txt"
        with open(p, 'r') as file:
            for line in file:
                line = line.strip()
                if line:  # Пропускаем пустые строки
                    try:
                        weight = float(line)
                        q_i.append(weight)
                    except ValueError:
                        print(f"Предупреждение: не удалось преобразовать строку '{line}' в float")
        q.append(q_i)

def plot_solution(points, weights, sample_fraction=0.1):
    unique_r, unique_z = [], []
    for point in points:
        if point[0] not in unique_r: 
            unique_r.append(point[0])
        if point[1] not in unique_z: 
            unique_z.append(point[1])
    for i in range(75):
        R, Z = np.meshgrid(unique_r, unique_z)
        q_a = []
        for ii in range(len(unique_z)):
            q_a.append(q[i][len(unique_r) * ii : len(unique_r) * (ii + 1)])
        W = q_a
        cnt = plt.contourf(R, Z, W, 40, cmap = 'viridis')
        plt.colorbar(cnt)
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
        duration=200,  # Задержка между кадрами (мс)
        loop=0         # 0 - бесконечный цикл
    )

read_points()
read_solutions()
plot_solution(points, q)
make_gif()
