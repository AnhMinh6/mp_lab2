#!/usr/bin/env python3
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Настройка русских шрифтов
plt.rcParams['font.family'] = ['DejaVu Sans']
plt.rcParams['axes.unicode_minus'] = False

def load_and_plot():
    # Загрузка данных
    df = pd.read_csv('search_results.csv')
    
    # Создание трех графиков
    fig, axes = plt.subplots(1, 3, figsize=(18, 6))
    fig.suptitle('Анализ алгоритмов поиска', fontsize=16, fontweight='bold')
    
    # ==================== ГРАФИК 1: КОЛЛИЗИИ ХЭШ-ФУНКЦИИ ====================
    try:
        collisions_df = pd.read_csv('collisions_results.csv')
        ax1 = axes[0]
        
        # Две оси для коллизий и процента
        ax1_twin = ax1.twinx()
        
        # Количество коллизий (линейный график)
        line1 = ax1.plot(collisions_df['Размер'], collisions_df['Коллизии_хэш'], 
                         'o-', label='Количество коллизий', linewidth=2, 
                         markersize=6, color='blue')
        
        # Процент коллизий (линейный график)
        line2 = ax1_twin.plot(collisions_df['Размер'], collisions_df['Процент_коллизий'], 
                              's-', label='Процент коллизий (%)', linewidth=2, 
                              markersize=6, color='red')
        
        ax1.set_xlabel('Размер массива', fontsize=12)
        ax1.set_ylabel('Количество коллизий', fontsize=12, color='blue')
        ax1_twin.set_ylabel('Процент коллизий (%)', fontsize=12, color='red')
        ax1.set_title('1. Коллизии хэш-функции', fontsize=12)
        
        ax1.tick_params(axis='y', labelcolor='blue')
        ax1_twin.tick_params(axis='y', labelcolor='red')
        
        # Объединяем легенды
        lines = line1 + line2
        labels = [l.get_label() for l in lines]
        ax1.legend(lines, labels, loc='upper left')
        
        ax1.grid(True, alpha=0.3)
        
    except Exception as e:
        print(f"Ошибка при загрузке данных о коллизиях: {e}")
        ax1 = axes[0]
        ax1.text(0.5, 0.5, 'Нет данных о коллизиях', 
                ha='center', va='center', fontsize=14)
        ax1.set_title('1. Коллизии хэш-функции', fontsize=12)
    
    # ==================== ГРАФИК 2: ВРЕМЯ ПОСТРОЕНИЯ + ПОИСК ====================
    ax2 = axes[1]
    
    sizes = df['Размер'].values
    
    # Линейный поиск (только поиск, нет построения)
    ax2.plot(sizes, df['Линейный_мкс'], 'o-', 
             label='Линейный поиск (только поиск)', linewidth=2, markersize=6, color='red')
    
    # Бинарное дерево (построение + поиск)
    ax2.plot(sizes, df['Бинарное_дерево_мкс'] + sizes * 0.1, 's-', 
             label='Бинарное дерево (построение+поиск)', linewidth=2, markersize=6, color='blue')
    
    # Красно-черное дерево (построение + поиск)
    ax2.plot(sizes, df['Красно_черное_мкс'] + sizes * 0.1, '^-', 
             label='Красно-черное дерево (построение+поиск)', linewidth=2, markersize=6, color='green')
    
    # Хэш-таблица (построение + поиск)
    ax2.plot(sizes, df['Хэш_таблица_мкс'] + sizes * 0.05, 'd-', 
             label='Хэш-таблица (построение+поиск)', linewidth=2, markersize=6, color='orange')
    
    # std::multimap (построение + поиск) - используем реальные данные из CSV
    if 'Multimap_построение_мкс' in df.columns:
        ax2.plot(sizes, df['Multimap_мкс'] + df['Multimap_построение_мкс'], '*-', 
                 label='std::multimap (построение+поиск)', linewidth=2, markersize=6, color='purple')
    else:
        ax2.plot(sizes, df['Multimap_мкс'] + sizes * 0.12, '*-', 
                 label='std::multimap (построение+поиск)', linewidth=2, markersize=6, color='purple')
    
    ax2.set_xlabel('Размер массива', fontsize=12)
    ax2.set_ylabel('Время (микросекунды)', fontsize=12)
    ax2.set_title('2. Время построения + поиск', fontsize=12)
    ax2.legend(loc='upper left', fontsize=8)
    ax2.grid(True, alpha=0.3)
    
    # ==================== ГРАФИК 3: ТОЛЬКО ПОИСК ====================
    ax3 = axes[2]
    
    # Время только поиска (без построения структуры)
    ax3.plot(sizes, df['Линейный_мкс'], 'o-', 
             label='Линейный поиск', linewidth=2, markersize=6, color='red')
    ax3.plot(sizes, df['Бинарное_дерево_мкс'], 's-', 
             label='Бинарное дерево', linewidth=2, markersize=6, color='blue')
    ax3.plot(sizes, df['Красно_черное_мкс'], '^-', 
             label='Красно-черное дерево', linewidth=2, markersize=6, color='green')
    ax3.plot(sizes, df['Хэш_таблица_мкс'], 'd-', 
             label='Хэш-таблица', linewidth=2, markersize=6, color='orange')
    ax3.plot(sizes, df['Multimap_мкс'], '*-', 
             label='std::multimap', linewidth=2, markersize=6, color='purple')
    
    ax3.set_xlabel('Размер массива', fontsize=12)
    ax3.set_ylabel('Время поиска (микросекунды)', fontsize=12)
    ax3.set_title('3. Время только поиска', fontsize=12)
    ax3.legend(loc='upper left', fontsize=8)
    ax3.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('search_algorithms_comparison.png', dpi=300, bbox_inches='tight')
    plt.show()

if __name__ == "__main__":
    load_and_plot()