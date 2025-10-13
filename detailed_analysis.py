# detailed_analysis.py
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from scipy.optimize import curve_fit

# Загружаем данные
df = pd.read_csv('results/matrix_benchmark_all.csv')
ijk_data = df[df['algorithm'] == 'ijk']

sizes = ijk_data['matrix_size']
times = ijk_data['time_ms']

# Функции для сравнения
def quadratic_func(x, a, b, c):
    return a * x**2 + b * x + c

def cubic_func(x, a, b, c):
    return a * x**3 + b * x**2 + c * x

def n_cubed_func(x, a):
    return a * x**3

# Аппроксимации
plt.figure(figsize=(10, 6))

x_fit = np.linspace(min(sizes), max(sizes), 100)

# Квадратичная
popt_quad, pcov_quad = curve_fit(quadratic_func, sizes, times)
y_quad = quadratic_func(x_fit, *popt_quad)

# Кубическая  
popt_cubic, pcov_cubic = curve_fit(cubic_func, sizes, times)
y_cubic = cubic_func(x_fit, *popt_cubic)

# Чистая O(n³)
popt_n3, pcov_n3 = curve_fit(n_cubed_func, sizes, times)
y_n3 = n_cubed_func(x_fit, *popt_n3)

plt.plot(sizes, times, 'bo-', label='Реальные данные (ijk)', linewidth=2)
plt.plot(x_fit, y_quad, 'r--', label=f'Квадратичная: {popt_quad[0]:.2e}*n² + {popt_quad[1]:.2e}*n + {popt_quad[2]:.2f}')
plt.plot(x_fit, y_cubic, 'g--', label=f'Кубическая: {popt_cubic[0]:.2e}*n³ + {popt_cubic[1]:.2e}*n² + {popt_cubic[2]:.2e}*n')
plt.plot(x_fit, y_n3, 'm--', label=f'O(n³): {popt_n3[0]:.2e}*n³')

plt.xlabel('Размер матрицы (n)')
plt.ylabel('Время (мс)')
plt.title('Аппроксимация сложности алгоритма ijk')
plt.legend()
plt.grid(True, alpha=0.3)
plt.savefig('results/plots/ijk_complexity_analysis.png', dpi=300, bbox_inches='tight')
plt.show()

# Вычисляем R² для оценки качества аппроксимации
def r_squared(y_real, y_pred):
    ss_res = np.sum((y_real - y_pred) ** 2)
    ss_tot = np.sum((y_real - np.mean(y_real)) ** 2)
    return 1 - (ss_res / ss_tot)

r2_quad = r_squared(times, quadratic_func(sizes, *popt_quad))
r2_cubic = r_squared(times, cubic_func(sizes, *popt_cubic))
r2_n3 = r_squared(times, n_cubed_func(sizes, *popt_n3))

print(f"Качество аппроксимации (R²):")
print(f"Квадратичная: {r2_quad:.4f}")
print(f"Кубическая: {r2_cubic:.4f}")
print(f"O(n³): {r2_n3:.4f}")