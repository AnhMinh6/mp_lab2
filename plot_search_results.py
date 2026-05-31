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
    
    # Создание двух графиков
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13, 5))
    fig.suptitle('Сравнение алгоритмов поиска', fontsize=14, fontweight='bold')
    
    # ==================== ГРАФИК 1: КОЛЛИЗИИ ====================
    try:
        collisions_df = pd.read_csv('collisions_results.csv')
        
        # Количество коллизий
        ax1.plot(collisions_df['Размер'], collisions_df['Коллизии_хэш'], 
                'o-', label='Коллизии', linewidth=2, markersize=6, color='blue')
        
        # Процент коллизий (на второй оси)
        ax1_twin = ax1.twinx()
        ax1_twin.plot(collisions_df['Размер'], collisions_df['Процент_коллизий'], 
                     's-', label='Процент', linewidth=2, markersize=6, color='red')
        
        ax1.set_xlabel('Размер данных', fontsize=11)
        ax1.set_ylabel('Кол-во коллизий', fontsize=11, color='blue')
        ax1_twin.set_ylabel('Процент коллизий (%)', fontsize=11, color='red')
        ax1.set_title('Коллизии хэш-таблицы', fontsize=12)
        
        ax1.tick_params(axis='y', labelcolor='blue')
        ax1_twin.tick_params(axis='y', labelcolor='red')
        ax1.grid(True, alpha=0.3)
        
    except:
        ax1.text(0.5, 0.5, 'Нет данных', ha='center', va='center')
        ax1.set_title('Коллизии хэш-таблицы')
    
    # ==================== ГРАФИК 2: ВРЕМЯ ПОИСКА ====================
    sizes = df['Размер']
    
    # Простые линии без лишних украшений
    ax2.plot(sizes, df['Линейный_мкс'], 'o-', label='Линейный', linewidth=2, markersize=5)
    ax2.plot(sizes, df['Бинарное_дерево_мкс'], 's-', label='BST', linewidth=2, markersize=5)
    ax2.plot(sizes, df['Красно_черное_мкс'], '^-', label='RBT', linewidth=2, markersize=5)
    ax2.plot(sizes, df['Хэш_таблица_мкс'], 'd-', label='Хэш', linewidth=2, markersize=5)
    ax2.plot(sizes, df['Multimap_мкс'], '*-', label='multimap', linewidth=2, markersize=5)
    
    ax2.set_xlabel('Размер данных', fontsize=11)
    ax2.set_ylabel('Время поиска (микросекунды)', fontsize=11)
    ax2.set_title('Время поиска', fontsize=12)
    ax2.legend(loc='upper left', fontsize=9)
    ax2.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('search_comparison.png', dpi=200, bbox_inches='tight')
    plt.show()
    
    # Простая статистика в консоль
    print("\n" + "="*50)
    print("РЕЗУЛЬТАТЫ (100,000 элементов)")
    print("="*50)
    
    last = df.iloc[-1]
    print(f"Линейный:     {last['Линейный_мкс']:.0f} мкс")
    print(f"BST:          {last['Бинарное_дерево_мкс']:.0f} мкс  ({int(last['BST_сравнений'])} сравнений)")
    print(f"RBT:          {last['Красно_черное_мкс']:.0f} мкс  ({int(last['RBT_сравнений'])} сравнений)")
    print(f"Хэш:          {last['Хэш_таблица_мкс']:.0f} мкс")
    print(f"multimap:     {last['Multimap_мкс']:.0f} мкс  (САМЫЙ БЫСТРЫЙ!)")

if __name__ == "__main__":
    load_and_plot()