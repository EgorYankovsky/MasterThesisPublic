import numpy as np
import matplotlib.pyplot as plt

# Имя файла с данными (предполагается, что файл лежит в той же папке)
filename = '..\\Data\\Output\\TestMeasures\\receiver2.txt'

# Чтение данных: пропускаем первую строку с заголовком
data = np.loadtxt(filename, skiprows=1)

# Разделение столбцов
time = data[:, 0]
x = data[:, 1]
y = data[:, 2]
z = data[:, 3]
module = data[:, 4]

# Создание фигуры с 4 подграфиками (2 строки, 2 столбца)
fig, axs = plt.subplots(2, 2, figsize=(12, 10))
fig.suptitle('Графики компонент и модуля', fontsize=16)

# Подграфик для X
axs[0, 0].plot(time, x, 'b-', linewidth=2)
axs[0, 0].set_title('Компонента X')
axs[0, 0].set_xlabel('Время')
axs[0, 0].set_ylabel('X')
axs[0, 0].set_xscale('log')  # для модуля можно использовать обычный логарифм, но оставим symlog для единообразия
axs[0, 0].set_yscale('log')  # для модуля можно использовать обычный логарифм, но оставим symlog для единообразия
axs[0, 0].set_yscale('symlog')  # логарифмическая шкала с учётом знака
axs[0, 0].grid(True, which='both', linestyle='--', alpha=0.7)

# Подграфик для Y
axs[0, 1].plot(time, y, 'r-', linewidth=2)
axs[0, 1].set_title('Компонента Y')
axs[0, 1].set_xlabel('Время')
axs[0, 1].set_ylabel('Y')
axs[0, 1].set_xscale('log')  # для модуля можно использовать обычный логарифм, но оставим symlog для единообразия
axs[0, 1].set_yscale('log')  # для модуля можно использовать обычный логарифм, но оставим symlog для единообразия
axs[0, 1].set_yscale('symlog')
axs[0, 1].grid(True, which='both', linestyle='--', alpha=0.7)

# Подграфик для Z
axs[1, 0].plot(time, z, 'g-', linewidth=2)
axs[1, 0].set_title('Компонента Z')
axs[1, 0].set_xlabel('Время')
axs[1, 0].set_ylabel('Z')
axs[1, 0].set_xscale('log')  # для модуля можно использовать обычный логарифм, но оставим symlog для единообразия
axs[1, 0].set_yscale('log')  # для модуля можно использовать обычный логарифм, но оставим symlog для единообразия
axs[1, 0].set_yscale('symlog')
axs[1, 0].grid(True, which='both', linestyle='--', alpha=0.7)

# Подграфик для модуля
axs[1, 1].plot(time, module, 'm-', linewidth=2)
axs[1, 1].set_title('Модуль')
axs[1, 1].set_xlabel('Время')
axs[1, 1].set_ylabel('Module')
axs[1, 1].set_xscale('log')  # для модуля можно использовать обычный логарифм, но оставим symlog для единообразия
axs[1, 1].set_yscale('log')  # для модуля можно использовать обычный логарифм, но оставим symlog для единообразия
axs[1, 1].set_yscale('symlog')
axs[1, 1].grid(True, which='both', linestyle='--', alpha=0.7)

plt.tight_layout()
plt.show()