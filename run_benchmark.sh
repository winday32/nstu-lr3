#!/bin/bash

echo "=========================================="
echo "ЗАПУСК BENCHMARK ТЕСТОВ"
echo "=========================================="

cd build

echo "Сборка benchmark..."
cmake -DBUILD_BENCHMARK=ON ..
make benchmark -j$(nproc)

echo "Запуск benchmark тестов..."
./benchmark \
    --benchmark_out=benchmark_results.json \
    --benchmark_out_format=json \
    --benchmark_counters_tabular=true \
    --benchmark_repetitions=3 \
    --benchmark_report_aggregates_only=true \
    --benchmark_display_aggregates_only=true

echo "Генерация текстового отчета..."
echo "=========================================="
echo "РЕЗУЛЬТАТЫ BENCHMARK"
echo "=========================================="

# Простой анализ результатов
python3 -c "
import json
import statistics

with open('benchmark_results.json') as f:
    data = json.load(f)

print(f\"Всего тестов: {len(data['benchmarks'])}\")
print()

# Группировка по структурам
structures = {}
for bench in data['benchmarks']:
    name = bench['name']
    if '/' in name:
        struct = name.split('_')[1].split('/')[0]
    else:
        struct = name.split('_')[1]
    
    if struct not in structures:
        structures[struct] = []
    
    structures[struct].append({
        'name': bench['name'],
        'time': bench['real_time'],
        'unit': bench['time_unit']
    })

# Вывод по структурам
for struct, tests in structures.items():
    print(f\"=== {struct.upper()} ===\")
    for test in tests:
        time_str = f\"{test['time']:.2f} {test['unit']}\"
        print(f\"  {test['name']:60} {time_str:>15}\")
    print()
"

echo "Создание графиков..."
python3 -c "
import json
import matplotlib.pyplot as plt
import numpy as np

with open('benchmark_results.json') as f:
    data = json.load(f)

# Фильтрация тестов с Range
range_tests = [b for b in data['benchmarks'] if 'range' in b['name'].lower()]
if range_tests:
    fig, axes = plt.subplots(2, 3, figsize=(15, 10))
    axes = axes.flatten()
    
    for i, test in enumerate(range_tests[:6]):
        ax = axes[i]
        name = test['name']
        ax.set_title(name[:30] + '...' if len(name) > 30 else name)
        # Здесь можно добавить графики если есть данные по разным размерам
    
    plt.tight_layout()
    plt.savefig('benchmark_charts.png', dpi=100)
    print('Графики сохранены в benchmark_charts.png')
"

echo "=========================================="
echo "ИТОГИ:"
echo "  Benchmark тесты выполнены"
echo "  Результаты в benchmark_results.json"
echo "  Сводка выше"
echo "=========================================="
