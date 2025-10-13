import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from scipy.optimize import curve_fit
import os

# Создаем папку для графиков
os.makedirs('results/plots', exist_ok=True)

# Загружаем данные
df = pd.read_csv('results/matrix_benchmark_all.csv')
print("Данные:")
print(df.head())
print("\nСтатистика:")
print(df.groupby('algorithm')['time_ms'].describe())

# Создаем сводную таблицу
pivot_df = df.pivot_table(values='time_ms', index='matrix_size', columns='algorithm')
print("\nСводная таблица:")
print(pivot_df)

# Функции для аппроксимации
def linear_func(x, a, b):
    return a * x + b

def quadratic_func(x, a, b, c):
    return a * x**2 + b * x + c

def cubic_func(x, a, b, c, d):
    return a * x**3 + b * x**2 + c * x + d

def n_log_n_func(x, a, b):
    return a * x * np.log(x) + b

# Создаем график
plt.figure(figsize=(12, 8))

# Цвета для разных алгоритмов
colors = ['red', 'blue', 'green', 'orange', 'purple', 'brown']
algorithms = pivot_df.columns

for i, algo in enumerate(algorithms):
    sizes = pivot_df.index
    times = pivot_df[algo]
    
    # Основной график
    plt.plot(sizes, times, 'o-', label=algo, color=colors[i], linewidth=2, markersize=6)
    
    # Аппроксимация для ijk (базовый алгоритм)
    if algo == 'ijk':
        x_fit = np.linspace(min(sizes), max(sizes), 100)
        
        # Пробуем разные аппроксимации
        try:
            # Квадратичная аппроксимация (O(n^3) для наивного умножения)
            popt_quad, _ = curve_fit(quadratic_func, sizes, times)
            y_quad = quadratic_func(x_fit, *popt_quad)
            plt.plot(x_fit, y_quad, '--', color='black', alpha=0.7, 
                    label=f'Квадратичная аппроксимация (O(n³))')
            
            # Кубическая аппроксимация
            popt_cubic, _ = curve_fit(cubic_func, sizes, times)
            y_cubic = cubic_func(x_fit, *popt_cubic)
            plt.plot(x_fit, y_cubic, ':', color='gray', alpha=0.7, 
                    label=f'Кубическая аппроксимация')
            
            print(f"\nАппроксимация для {algo}:")
            print(f"Квадратичная: {popt_quad[0]:.6f}*n² + {popt_quad[1]:.6f}*n + {popt_quad[2]:.6f}")
            print(f"Кубическая: {popt_cubic[0]:.6f}*n³ + {popt_cubic[1]:.6f}*n² + {popt_cubic[2]:.6f}*n + {popt_cubic[3]:.6f}")
            
        except Exception as e:
            print(f"Ошибка аппроксимации для {algo}: {e}")

plt.xlabel('Размер матрицы (n x n)')
plt.ylabel('Время выполнения (мс)')
plt.title('Сравнение производительности алгоритмов умножения матриц')
plt.legend()
plt.grid(True, alpha=0.3)
plt.savefig('results/plots/performance_comparison.png', dpi=300, bbox_inches='tight')
plt.show()

# Отдельный график с логарифмической шкалой
plt.figure(figsize=(12, 8))
for i, algo in enumerate(algorithms):
    sizes = pivot_df.index
    times = pivot_df[algo]
    plt.loglog(sizes, times, 'o-', label=algo, color=colors[i], linewidth=2, markersize=6)

plt.xlabel('Размер матрицы (n x n) - логарифмическая шкала')
plt.ylabel('Время выполнения (мс) - логарифмическая шкала')
plt.title('Производительность алгоритмов (логарифмическая шкала)')
plt.legend()
plt.grid(True, alpha=0.3)
plt.savefig('results/plots/performance_loglog.png', dpi=300, bbox_inches='tight')
plt.show()

# График относительной производительности (относительно ijk)
plt.figure(figsize=(12, 8))
base_times = pivot_df['ijk']

for i, algo in enumerate(algorithms):
    if algo != 'ijk':
        relative_speed = base_times / pivot_df[algo]
        plt.plot(sizes, relative_speed, 's-', label=f'{algo} vs ijk', 
                color=colors[i], linewidth=2, markersize=6)

plt.xlabel('Размер матрицы (n x n)')
plt.ylabel('Относительная скорость (раз)')
plt.title('Относительная производительность алгоритмов (по сравнению с ijk)')
plt.legend()
plt.grid(True, alpha=0.3)
plt.savefig('results/plots/relative_performance.png', dpi=300, bbox_inches='tight')
plt.show()

# Анализ сложности для каждого алгоритма
print("\n" + "="*50)
print("АНАЛИЗ СЛОЖНОСТИ АЛГОРИТМОВ")
print("="*50)

for algo in algorithms:
    sizes = pivot_df.index
    times = pivot_df[algo]
    
    # Вычисляем отношение времени при увеличении размера в 2 раза
    if len(sizes) >= 2:
        ratios = []
        for i in range(1, len(sizes)):
            size_ratio = sizes[i] / sizes[i-1]
            time_ratio = times.iloc[i] / times.iloc[i-1]
            complexity_ratio = time_ratio / (size_ratio ** 3)  # Ожидаем O(n³)
            ratios.append(complexity_ratio)
        
        avg_ratio = np.mean(ratios)
        print(f"\n{algo}:")
        print(f"  Среднее отношение времени при увеличении n: {avg_ratio:.3f}")
        
        if avg_ratio > 0.8:
            print(f"  ↳ Похоже на O(n³) - классическое умножение")
        elif avg_ratio > 0.5:
            print(f"  ↳ Возможно O(n².⁵) - улучшенный доступ к кэшу")
        else:
            print(f"  ↳ Лучше чем O(n³) - хорошая локальность данных")

# Сохраняем сводную таблицу
pivot_df.to_csv('results/performance_summary.csv')
print(f"\nСводная таблица сохранена в: results/performance_summary.csv")