#!/usr/bin/env python3
import csv
import random
import os

first_names = ['Иван', 'Петр', 'Сидор', 'Анна', 'Елена', 'Михаил', 'Татьяна', 
               'Алексей', 'Николай', 'Дмитрий', 'Екатерина', 'Павел', 'Ольга', 
               'Егор', 'Ирина', 'Владимир', 'Наталья', 'Сергей', 'Марина', 'Андрей']

last_names = ['Иванов', 'Петров', 'Сидоров', 'Кузнецова', 'Соколова', 'Михайлов', 
              'Федорова', 'Алексеев', 'Николаев', 'Дмитриев', 'Волкова', 'Павлов', 
              'Семенова', 'Егоров', 'Новикова', 'Козлов', 'Морозова', 'Волков', 
              'Соловьева', 'Васильев']

departments_with_diagnoses = {
    'Кардиология': ['Гипертония', 'Аритмия', 'Ишемическая болезнь', 'Инфаркт миокарда', 'Сердечная недостаточность'],
    'Неврология': ['Мигрень', 'Инсульт', 'Эпилепсия', 'Невралгия', 'Рассеянный склероз'],
    'Педиатрия': ['ОРВИ', 'Ветрянка', 'Ангина', 'Бронхит', 'Корь', 'Скарлатина'],
    'Онкология': ['Лейкемия', 'Рак молочной железы', 'Лимфома', 'Опухоль мозга', 'Меланома'],
    'Хирургия': ['Аппендицит', 'Перелом', 'Грыжа', 'Желчекаменная болезнь', 'Панкреатит'],
    'Терапия': ['Пневмония', 'Бронхит', 'Грипп', 'Гастрит', 'Пиелонефрит'],
    'Травматология': ['Перелом', 'Вывих', 'Ушиб', 'Растяжение связок', 'Черепно-мозговая травма'],
    'Гинекология': ['Эндометриоз', 'Миома матки', 'Воспаление придатков', 'Киста яичника', 'Бесплодие']
}

def generate_patient():
    """Генерирует одного пациента"""
    first_name = random.choice(first_names)
    last_name = random.choice(last_names)
    full_name = f"{last_name} {first_name}"
    
    department = random.choice(list(departments_with_diagnoses.keys()))
    
    diagnosis = random.choice(departments_with_diagnoses[department])
    
    room_number = random.randint(1, 200)
    
    return {
        'FullName': full_name,
        'Department': department,
        'Diagnosis': diagnosis,
        'RoomNumber': room_number
    }

def generate_csv(filename, count):
    """Генерирует CSV файл с указанным количеством записей"""
    patients = [generate_patient() for _ in range(count)]
    
    with open(filename, 'w', newline='', encoding='utf-8') as csvfile:
        fieldnames = ['FullName', 'Department', 'Diagnosis', 'RoomNumber']
        writer = csv.DictWriter(csvfile, fieldnames=fieldnames)
        
        writer.writeheader()
        writer.writerows(patients)
    
    print(f"Сгенерирован файл: {filename} ({count} записей)")

def main():
    """Главная функция"""
    
    sizes = [100, 250, 500, 1000, 2500, 5000, 10000, 25000, 50000, 100000]
    
    if not os.path.exists('data'):
        os.makedirs('data')
        print("Создана папка 'data'")
    
    for size in sizes:
        filename = f'data/patients_{size}.csv'
        generate_csv(filename, size)
    
    demo_filename = 'patients_demo.csv'
    generate_csv(demo_filename, 20)
    
    print("Генерация завершена")
    
if __name__ == "__main__":
    main()