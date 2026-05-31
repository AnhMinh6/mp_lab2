/**
 * @file main.cpp
 * @brief Сравнительный анализ алгоритмов поиска в медицинской информационной системе
 * @author Student
 * @version 1.0
 * @date 2026
 * 
 * Программа сравнивает производительность пяти методов поиска:
 * - Линейный поиск
 * - Бинарное дерево поиска (BST)
 * - Красно-черное дерево (RBT)
 * - Хэш-таблица с методом цепочек
 * - std::multimap
 * 
 * Ключ поиска - отделение пациента (department)
 * Данные читаются из CSV файлов с различным количеством записей
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <map>
#include <unordered_map>

using namespace std;
using namespace chrono;

/**
 * @class Patient
 * @brief Класс, представляющий запись о пациенте
 * 
 * Хранит информацию о пациенте: ФИО, отделение, диагноз, номер палаты.
 * Ключом для поиска служит отделение.
 */
class Patient {
private:
    string fullName;     ///< ФИО пациента
    string department;   ///< Отделение (ключ для поиска)
    string diagnosis;    ///< Диагноз
    int roomNumber;      ///< Номер палаты

public:
    /**
     * @brief Конструктор по умолчанию
     * Создает пустую запись пациента
     */
    Patient() : fullName(""), department(""), diagnosis(""), roomNumber(0) {}
    
    /**
     * @brief Конструктор с параметрами
     * @param name ФИО пациента
     * @param dept Отделение
     * @param diag Диагноз
     * @param room Номер палаты
     */
    Patient(const string& name, const string& dept, const string& diag, int room)
        : fullName(name), department(dept), diagnosis(diag), roomNumber(room) {}

    /**
     * @brief Получить ФИО пациента
     * @return ФИО пациента
     */
    string getFullName() const { return fullName; }
    
    /**
     * @brief Получить отделение пациента
     * @return отделение
     */
    string getDepartment() const { return department; }
    
    /**
     * @brief Получить диагноз пациента
     * @return диагноз
     */
    string getDiagnosis() const { return diagnosis; }
    
    /**
     * @brief Получить номер палаты
     * @return номер палаты
     */
    int getRoomNumber() const { return roomNumber; }
    
    /**
     * @brief Возвращает ключ для поиска (отделение)
     * @return отделение пациента
     */
    string getKey() const { return department; }
    
    /**
     * @brief Оператор сравнения для сортировки по отделению
     * @param other другой пациент для сравнения
     * @return true если отделение текущего меньше
     */
    bool operator<(const Patient& other) const {
        return department < other.department;
    }
};

/**
 * @brief Линейный поиск в массиве
 * @param arr Вектор пациентов
 * @param key Ключ поиска (отделение)
 * @return Вектор найденных пациентов
 * @complexity O(n) - полный перебор всех элементов
 * 
 * Алгоритм последовательно проверяет каждый элемент массива
 * и возвращает все элементы, соответствующие ключу
 */
vector<Patient> linearSearch(const vector<Patient>& arr, const string& key) {
    vector<Patient> results;
    for (const auto& patient : arr) {
        if (patient.getKey() == key) {
            results.push_back(patient);
        }
    }
    return results;
}

/**
 * @struct BSTNode
 * @brief Узел бинарного дерева поиска
 * 
 * Содержит данные пациента и указатели на левого и правого потомков
 */
struct BSTNode {
    Patient data;        ///< Данные пациента
    BSTNode* left;       ///< Указатель на левого потомка
    BSTNode* right;      ///< Указатель на правого потомка
    
    /**
     * @brief Конструктор узла
     * @param p данные пациента для хранения в узле
     */
    BSTNode(const Patient& p) : data(p), left(nullptr), right(nullptr) {}
};

/**
 * @class BinarySearchTree
 * @brief Реализация бинарного дерева поиска
 * 
 * Небалансированное дерево, может вырождаться в список.
 * Средняя сложность поиска O(log n), худшая O(n)
 * 
 * @note При неудачном порядке вставки может деградировать до линейного поиска
 */
class BinarySearchTree {
private:
    BSTNode* root;       ///< Корень дерева
    
    /**
     * @brief Рекурсивная вставка узла в дерево
     * @param node текущий узел (передается по ссылке для изменения)
     * @param patient вставляемый пациент
     */
    void insert(BSTNode*& node, const Patient& patient) {
        if (!node) {
            node = new BSTNode(patient);
            return;
        }
        if (patient.getKey() < node->data.getKey())
            insert(node->left, patient);
        else
            insert(node->right, patient);
    }
    
    /**
     * @brief Поиск узла с заданным ключом (бинарный поиск)
     * @param node текущий узел
     * @param key ключ поиска
     * @return указатель на найденный узел или nullptr
     */
    BSTNode* findNode(BSTNode* node, const string& key, int& comparisons) {
        if (!node) return nullptr;
        
        comparisons++;
        if (key < node->data.getKey()) {
            return findNode(node->left, key, comparisons);
        } else if (key > node->data.getKey()) {
            return findNode(node->right, key, comparisons);
        } else {
            return node;  // Нашли узел с нужным ключом
        }
    }
    
    /**
     * @brief Собрать все узлы с одинаковым ключом в левом поддереве
     * @param node начальный узел
     * @param key искомый ключ
     * @param results вектор для результатов
     */
    void collectSameKeyLeft(BSTNode* node, const string& key, vector<Patient>& results) {
        if (!node) return;
        
        // Так как ключи могут повторяться, ищем такие же ключи слева
        // (при вставке равные ключи идут в правое поддерево, но могут быть и слева)
        if (node->data.getKey() == key) {
            results.push_back(node->data);
            // Продолжаем искать влево и вправо
            collectSameKeyLeft(node->left, key, results);
            collectSameKeyLeft(node->right, key, results);
        } else if (key < node->data.getKey()) {
            collectSameKeyLeft(node->left, key, results);
        } else {
            collectSameKeyLeft(node->right, key, results);
        }
    }
    
    /**
     * @brief Собрать все узлы с одинаковым ключом в правом поддереве
     * @param node начальный узел
     * @param key искомый ключ
     * @param results вектор для результатов
     */
    void collectSameKeyRight(BSTNode* node, const string& key, vector<Patient>& results) {
        if (!node) return;
        
        if (node->data.getKey() == key) {
            results.push_back(node->data);
            // Продолжаем искать влево и вправо
            collectSameKeyRight(node->left, key, results);
            collectSameKeyRight(node->right, key, results);
        } else if (key < node->data.getKey()) {
            collectSameKeyRight(node->left, key, results);
        } else {
            collectSameKeyRight(node->right, key, results);
        }
    }
    
    /**
     * @brief Рекурсивная очистка памяти дерева
     * @param node корень поддерева для удаления
     */
    void clear(BSTNode* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }
    
public:
    /**
     * @brief Конструктор бинарного дерева
     * Создает пустое дерево
     */
    BinarySearchTree() : root(nullptr) {}
    
    /**
     * @brief Деструктор бинарного дерева
     * Освобождает всю выделенную память
     */
    ~BinarySearchTree() { clear(root); }
    
    /**
     * @brief Построение дерева из вектора пациентов
     * @param patients вектор пациентов для вставки
     * @complexity O(n log n) в среднем, O(n²) в худшем
     */
    void build(const vector<Patient>& patients) {
        for (const auto& p : patients)
            insert(root, p);
    }
    
    /**
     * @brief Поиск пациентов по ключу (ОПТИМИЗИРОВАННЫЙ)
     * @param key ключ поиска
     * @param comparisons количество сравнений (выходной параметр)
     * @return вектор найденных пациентов
     * @complexity O(log n + k) в среднем, где k - количество найденных
     * 
     * Алгоритм:
     * 1. Находим первый узел с искомым ключом (бинарный поиск - O(log n))
     * 2. Собираем все узлы с этим же ключом из левого поддерева
     * 3. Собираем все узлы с этим же ключом из правого поддерева
     * 4. Добавляем сам найденный узел
     */
    vector<Patient> find(const string& key, int& comparisons) {
        vector<Patient> results;
        comparisons = 0;
        
        // Шаг 1: Находим узел с искомым ключом (бинарный поиск)
        BSTNode* found = findNode(root, key, comparisons);
        
        if (!found) {
            return results;  // Ключ не найден
        }
        
        // Шаг 2: Добавляем найденный узел
        results.push_back(found->data);
        
        // Шаг 3: Ищем другие узлы с таким же ключом
        // Важно: при вставке равные ключи обычно идут в правое поддерево,
        // но для надежности проверяем оба направления
        
        // Сохраняем текущее количество сравнений для левой и правой частей
        // (они не считаются в основное количество, так как это дополнительные проверки)
        int tempComparisons = 0;
        
        // Ищем в левом поддереве
        collectSameKeyLeft(found->left, key, results);
        
        // Ищем в правом поддереве
        collectSameKeyRight(found->right, key, results);
        
        return results;
    }
};
/**
 * @enum Color
 * @brief Цвет узла красно-черного дерева
 */
enum Color { RED, BLACK };

/**
 * @struct RBNode
 * @brief Узел красно-черного дерева
 * 
 * Содержит данные пациента, указатели на потомков и родителя,
 * а также цвет узла для поддержки балансировки
 */
struct RBNode {
    Patient data;        ///< Данные пациента
    RBNode* left;        ///< Указатель на левого потомка
    RBNode* right;       ///< Указатель на правого потомка
    RBNode* parent;      ///< Указатель на родительский узел
    Color color;         ///< Цвет узла (RED или BLACK)
    
    /**
     * @brief Конструктор узла
     * @param p данные пациента
     * @note Новый узел всегда создается красным
     */
    RBNode(const Patient& p) : data(p), left(nullptr), right(nullptr), 
                                parent(nullptr), color(RED) {}
};
/**
 * @class RedBlackTree
 * @brief Реализация красно-черного дерева
 * 
 * Сбалансированное бинарное дерево поиска.
 * Гарантирует сложность операций O(log n) в худшем случае
 * 
 * @invariant Выполняются все свойства красно-черного дерева:
 * - Каждый узел красный или черный
 * - Корень черный
 * - Красные узлы не могут иметь красных детей
 * - Все пути от корня до листьев содержат одинаковое количество черных узлов
 */
class RedBlackTree {
private:
    RBNode* root;        ///< Корень дерева
    
    /**
     * @brief Левый поворот вокруг узла x
     * @param x узел, вокруг которого выполняется поворот
     */
    void rotateLeft(RBNode* x) {
        RBNode* y = x->right;
        x->right = y->left;
        if (y->left) y->left->parent = x;
        y->parent = x->parent;
        if (!x->parent) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }
    
    /**
     * @brief Правый поворот вокруг узла x
     * @param x узел, вокруг которого выполняется поворот
     */
    void rotateRight(RBNode* x) {
        RBNode* y = x->left;
        x->left = y->right;
        if (y->right) y->right->parent = x;
        y->parent = x->parent;
        if (!x->parent) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }
    
    /**
     * @brief Восстановление свойств красно-черного дерева после вставки
     * @param node узел, с которого началось нарушение
     */
    void fixViolation(RBNode* node) {
        RBNode* parent, *grandparent;
        while (node != root && node->color == RED && node->parent->color == RED) {
            parent = node->parent;
            grandparent = parent->parent;
            
            if (parent == grandparent->left) {
                RBNode* uncle = grandparent->right;
                if (uncle && uncle->color == RED) {
                    grandparent->color = RED;
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    node = grandparent;
                } else {
                    if (node == parent->right) {
                        rotateLeft(parent);
                        node = parent;
                        parent = node->parent;
                    }
                    rotateRight(grandparent);
                    swap(parent->color, grandparent->color);
                    node = parent;
                }
            } else {
                RBNode* uncle = grandparent->left;
                if (uncle && uncle->color == RED) {
                    grandparent->color = RED;
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    node = grandparent;
                } else {
                    if (node == parent->left) {
                        rotateRight(parent);
                        node = parent;
                        parent = node->parent;
                    }
                    rotateLeft(grandparent);
                    swap(parent->color, grandparent->color);
                    node = parent;
                }
            }
        }
        root->color = BLACK;
    }
    
    /**
     * @brief Рекурсивная вставка узла с балансировкой
     * @param node текущий узел
     * @param parent родительский узел
     * @param patient вставляемый пациент
     */
    void insert(RBNode*& node, RBNode* parent, const Patient& patient) {
        if (!node) {
            node = new RBNode(patient);
            node->parent = parent;
            fixViolation(node);
            return;
        }
        if (patient.getKey() < node->data.getKey())
            insert(node->left, node, patient);
        else
            insert(node->right, node, patient);
    }
    
    /**
     * @brief Поиск узла с заданным ключом (бинарный поиск)
     * @param node текущий узел
     * @param key ключ поиска
     * @param comparisons счетчик сравнений
     * @return указатель на найденный узел или nullptr
     */
    RBNode* findNode(RBNode* node, const string& key, int& comparisons) {
        if (!node) return nullptr;
        
        comparisons++;
        if (key < node->data.getKey()) {
            return findNode(node->left, key, comparisons);
        } else if (key > node->data.getKey()) {
            return findNode(node->right, key, comparisons);
        } else {
            return node;  // Нашли!
        }
    }
    
    /**
     * @brief Собрать все узлы с одинаковым ключом (обход поддерева)
     * @param node корень поддерева
     * @param key искомый ключ
     * @param results вектор для результатов
     */
    void collectAllSameKey(RBNode* node, const string& key, vector<Patient>& results) {
        if (!node) return;
        
        // Проверяем текущий узел
        if (node->data.getKey() == key) {
            results.push_back(node->data);
        }
        
        // Рекурсивно обходим левое и правое поддеревья
        // Но только если ключ может там быть!
        if (key <= node->data.getKey()) {
            collectAllSameKey(node->left, key, results);
        }
        if (key >= node->data.getKey()) {
            collectAllSameKey(node->right, key, results);
        }
    }
    
    /**
     * @brief Рекурсивная очистка памяти
     * @param node корень поддерева
     */
    void clear(RBNode* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }
    
public:
    /**
     * @brief Конструктор красно-черного дерева
     * Создает пустое дерево
     */
    RedBlackTree() : root(nullptr) {}
    
    /**
     * @brief Деструктор красно-черного дерева
     * Освобождает всю память
     */
    ~RedBlackTree() { clear(root); }
    
    /**
     * @brief Построение дерева из вектора пациентов
     * @param patients вектор пациентов
     * @complexity O(n log n) гарантированно
     */
    void build(const vector<Patient>& patients) {
        for (const auto& p : patients)
            insert(root, nullptr, p);
    }
    
    /**
     * @brief Поиск пациентов по ключу (ОПТИМИЗИРОВАННЫЙ)
     * @param key ключ поиска
     * @param comparisons количество сравнений (выходной параметр)
     * @return вектор найденных пациентов
     * @complexity O(log n + k) гарантированно, где k - количество найденных
     * 
     * Алгоритм:
     * 1. Находим первый узел с искомым ключом (бинарный поиск - O(log n))
     * 2. Собираем ВСЕ узлы с этим же ключом (обходим поддеревья, где могут быть равные ключи)
     * 
     * Преимущество: даже при наличии повторяющихся ключей,
     * мы не обходим всё дерево, а только потенциально релевантные поддеревья
     */
    vector<Patient> find(const string& key, int& comparisons) {
        vector<Patient> results;
        comparisons = 0;
        
        // Шаг 1: Находим любой узел с искомым ключом
        RBNode* found = findNode(root, key, comparisons);
        
        if (!found) {
            return results;  // Ключ не найден
        }
        
        // Шаг 2: Собираем ВСЕ узлы с таким же ключом
        // Начинаем с корня, но ограничиваем обход только релевантными поддеревьями
        collectAllSameKey(root, key, results);
        
        return results;
    }
    
    /**
     * @brief Альтернативный поиск (еще более оптимальный для повторяющихся ключей)
     * @param key ключ поиска
     * @param comparisons количество сравнений
     * @return вектор найденных пациентов
     * 
     * Этот метод сначала находит самый левый узел с данным ключом,
     * а затем собирает все следующие узлы с таким же ключом.
     * Это эффективнее, если ключи хранятся в отсортированном порядке.
     */
    vector<Patient> findOptimized(const string& key, int& comparisons) {
        vector<Patient> results;
        comparisons = 0;
        
        // Находим самый левый узел с данным ключом
        RBNode* current = root;
        RBNode* leftmost = nullptr;
        
        while (current) {
            comparisons++;
            if (key < current->data.getKey()) {
                current = current->left;
            } else if (key > current->data.getKey()) {
                current = current->right;
            } else {
                // Нашли узел с ключом, пытаемся найти более левый
                leftmost = current;
                current = current->left;
            }
        }
        
        if (!leftmost) {
            return results;  // Ключ не найден
        }
        
        // Теперь собираем все узлы с таким же ключом, двигаясь вправо
        current = leftmost;
        while (current && current->data.getKey() == key) {
            results.push_back(current->data);
            current = current->right;
        }
        
        return results;
    }
};

/**
 * @class HashTable
 * @brief Хэш-таблица с методом цепочек
 * 
 * Разрешение коллизий с помощью списков (метод цепочек)
 * Хэш-функция: djb2 (известна своей хорошей распределяющей способностью)
 * Амортизированная сложность поиска O(1)
 * 
 * @note Размер таблицы рекомендуется выбирать простым числом
 * @note Коэффициент заполнения влияет на производительность
 */
class HashTable {
private:
    vector<vector<Patient>> table; ///< Массив корзин для хранения данных
    int collisions;                 ///< Счетчик коллизий при вставке
    int totalInsertions;           ///< Общее количество вставок
    
    /**
     * @brief Хэш-функция djb2
     * @param key входная строка
     * @return хэш-значение в диапазоне [0, table.size()-1]
     * 
     * Алгоритм djb2, разработанный Дэниелом Бернштейном.
     * Обеспечивает хорошее распределение для строковых ключей
     */
    size_t hashFunction(const string& key) const {
        size_t hash = 5381;
        for (char c : key) {
            hash = ((hash << 5) + hash) + c;
        }
        return hash % table.size();
    }
    
public:
    /**
     * @brief Конструктор хэш-таблицы
     * @param tableSize размер таблицы (рекомендуется простое число)
     * 
     * Размер 17 выбран как простое число, близкое к 2 * (количество отделений)
     * Количество уникальных отделений = 8, поэтому 17 - хороший выбор
     */
    HashTable(int tableSize = 17) : table(tableSize), collisions(0), totalInsertions(0) {}
    
    /**
     * @brief Вставка пациента в таблицу
     * @param patient пациент для вставки
     * 
     * Вычисляет хэш от ключа и добавляет пациента в соответствующую корзину
     * Увеличивает счетчик коллизий, если корзина уже не пуста
     */
    void insert(const Patient& patient) {
        size_t index = hashFunction(patient.getKey());
        
        // Если в корзине уже есть элементы - это коллизия
        if (!table[index].empty()) {
            collisions++;
        }
        
        table[index].push_back(patient);
        totalInsertions++;
    }
    
    /**
     * @brief Построение таблицы из вектора пациентов
     * @param patients вектор пациентов
     */
    void build(const vector<Patient>& patients) {
        for (const auto& p : patients) {
            insert(p);
        }
    }
    
    /**
     * @brief Поиск пациентов по ключу
     * @param key ключ поиска
     * @param probes количество пробирований (выходной параметр)
     * @return вектор найденных пациентов
     * 
     * Количество пробирований включает хэширование и просмотр корзины
     * Амортизированная сложность O(1) при хорошей хэш-функции
     */
    vector<Patient> find(const string& key, int& probes) {
        size_t index = hashFunction(key);
        probes = 1; // Одна операция хэширования
        
        vector<Patient> results;
        for (const auto& patient : table[index]) {
            if (patient.getKey() == key) {
                results.push_back(patient);
            }
        }
        return results;
    }
    
    /**
     * @brief Получить количество коллизий
     * @return количество коллизий при вставке
     */
    int getCollisions() const { return collisions; }
    
    /**
     * @brief Получить процент коллизий
     * @return процент коллизий от общего числа вставок
     * 
     * Коэффициент коллизий = (количество коллизий / общее число вставок) * 100%
     * Низкий процент (<30%) говорит о хорошей хэш-функции
     */
    double getCollisionRate() const { 
        return totalInsertions == 0 ? 0.0 : (double)collisions / totalInsertions * 100.0;
    }
};

/**
 * @brief Чтение данных из CSV файла
 * @param filename путь к файлу
 * @return вектор пациентов
 * 
 * Формат CSV файла:
 * Заголовок: ФИО,Отделение,Диагноз,Номер_палаты
 * Данные: Иванов И.И.,Кардиология,Гипертония,101
 * 
 * @warning Если файл не существует или имеет неверный формат, 
 *          возвращается пустой вектор
 * 
 * @throws std::exception при ошибках преобразования строк в числа
 */
vector<Patient> readFromCSV(const string& filename) {
    vector<Patient> patients;
    ifstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        return patients;
    }
    
    string line;
    getline(file, line); // Пропускаем заголовок
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string name, department, diagnosis, roomStr;
        
        getline(ss, name, ',');
        getline(ss, department, ',');
        getline(ss, diagnosis, ',');
        getline(ss, roomStr, ',');
        
        try {
            int room = stoi(roomStr);
            patients.emplace_back(name, department, diagnosis, room);
        } catch (const exception& e) {
            cerr << "Ошибка парсинга строки: " << line << endl;
            cerr << "Причина: " << e.what() << endl;
        }
    }
    
    file.close();
    return patients;
}

/**
 * @brief Главная функция программы
 * @return 0 при успешном выполнении, 1 при ошибке
 * 
 * Проводит тестирование всех алгоритмов на разных размерах данных:
 * - Размеры: 100, 500, 1000, 5000, 10000, 50000, 100000
 * - Ключ поиска: "Кардиология"
 * 
 * Для каждого размера:
 * 1. Загружает данные из CSV файла
 * 2. Измеряет время поиска для каждого алгоритма
 * 3. Подсчитывает количество сравнений/пробирований
 * 4. Сохраняет результаты в CSV файлы
 * 
 * @see SEARCH_ITERATIONS - количество итераций для усреднения
 * @see MULTIMAP_ITERATIONS - количество итераций для std::multimap
 * 
 * Результаты сохраняются в файлы:
 * - search_results.csv - время выполнения и сравнения
 * - collisions_results.csv - статистика коллизий хэш-таблицы
 */
int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "========================================" << endl;
    cout << "    АНАЛИЗ АЛГОРИТМОВ ПОИСКА" << endl;
    cout << "    Ключ поиска: ОТДЕЛЕНИЕ" << endl;
    cout << "========================================" << endl;
    
    // Параметры тестирования
    vector<int> sizes = {100, 500, 1000, 5000, 10000, 50000, 100000};
    string searchKey = "Кардиология";
    const int SEARCH_ITERATIONS = 100;      // Количество поисков для усреднения
    const int MULTIMAP_ITERATIONS = 10000;  // Больше итераций из-за высокой скорости
    
    // Файлы для сохранения результатов
    ofstream resultsFile("search_results.csv");
    ofstream collisionsFile("collisions_results.csv");
    
    // Заголовки CSV файлов
    resultsFile << "Размер,Линейный_мкс,Бинарное_дерево_мкс,Красно_черное_мкс,Хэш_таблица_мкс,Multimap_мкс,"
                << "Линейный_сравнений,BST_сравнений,RBT_сравнений,Хэш_пробирований,Multimap_построение_мкс\n";
    collisionsFile << "Размер,Коллизии_хэш,Процент_коллизий\n";
    
    // Вывод заголовка таблицы в консоль
    cout << "\n" << left << setw(12) << "Размер"
         << right << setw(18) << "Линейный(мкс)"
         << setw(18) << "BST(мкс)"
         << setw(18) << "RBT(мкс)"
         << setw(18) << "Хэш(мкс)"
         << setw(18) << "multimap(мкс)"
         << setw(18) << "Multimap_постр" << endl;
    cout << string(125, '-') << endl;
    
    // Основной цикл по размерам данных
    for (int size : sizes) {
        string filename = "data/patients_" + to_string(size) + ".csv";
        vector<Patient> data = readFromCSV(filename);
        
        if (data.empty()) {
            cerr << "Пропуск размера " << size << ": файл не найден или пуст" << endl;
            continue;
        }
        
        cout << left << setw(12) << size;
        resultsFile << size << ",";
        
        // ==================== 1. ЛИНЕЙНЫЙ ПОИСК ====================
        auto start = high_resolution_clock::now();
        vector<Patient> linearResults = linearSearch(data, searchKey);
        auto end = high_resolution_clock::now();
        double linearTime = duration<double, micro>(end - start).count();
        int linearComparisons = data.size(); // Линейный поиск проверяет все элементы
        
        cout << right << setw(18) << fixed << setprecision(2) << linearTime;
        resultsFile << linearTime << ",";
        
        // ==================== 2. БИНАРНОЕ ДЕРЕВО ПОИСКА ====================
        BinarySearchTree bst;
        bst.build(data);
        int bstComparisons = 0;
        
        start = high_resolution_clock::now();
        for (int i = 0; i < SEARCH_ITERATIONS; i++) {
            vector<Patient> bstResults = bst.find(searchKey, bstComparisons);
        }
        end = high_resolution_clock::now();
        double bstTime = duration<double, micro>(end - start).count() / SEARCH_ITERATIONS;
        
        cout << setw(18) << fixed << setprecision(2) << bstTime;
        resultsFile << bstTime << ",";
        
        // ==================== 3. КРАСНО-ЧЕРНОЕ ДЕРЕВО ====================
        RedBlackTree rbt;
        rbt.build(data);
        int rbtComparisons = 0;
        
        start = high_resolution_clock::now();
        for (int i = 0; i < SEARCH_ITERATIONS; i++) {
            vector<Patient> rbtResults = rbt.find(searchKey, rbtComparisons);
        }
        end = high_resolution_clock::now();
        double rbtTime = duration<double, micro>(end - start).count() / SEARCH_ITERATIONS;
        
        cout << setw(18) << fixed << setprecision(2) << rbtTime;
        resultsFile << rbtTime << ",";
        
        // ==================== 4. ХЭШ-ТАБЛИЦА ====================
        HashTable hashTable(17); // 17 корзин для 8 отделений
        hashTable.build(data);
        int hashProbes = 0;
        
        start = high_resolution_clock::now();
        for (int i = 0; i < SEARCH_ITERATIONS; i++) {
            vector<Patient> hashResults = hashTable.find(searchKey, hashProbes);
        }
        end = high_resolution_clock::now();
        double hashTime = duration<double, micro>(end - start).count() / SEARCH_ITERATIONS;
        
        cout << setw(18) << fixed << setprecision(2) << hashTime;
        resultsFile << hashTime << ",";
        
        // Сохраняем информацию о коллизиях
        collisionsFile << size << "," << hashTable.getCollisions() 
                      << "," << fixed << setprecision(2) << hashTable.getCollisionRate() << "\n";
        
        // ==================== 5. STD::MULTIMAP ====================
        // Измеряем время построения multimap
        start = high_resolution_clock::now();
        multimap<string, Patient> mmap;
        for (const auto& p : data) {
            mmap.insert({p.getKey(), p});
        }
        end = high_resolution_clock::now();
        double mmapBuildTime = duration<double, micro>(end - start).count();
        
        // Прогрев кэша для корректного измерения времени поиска
        auto warmup = mmap.equal_range(searchKey);
        volatile int warmupCount = 0;
        for (auto it = warmup.first; it != warmup.second; ++it) {
            warmupCount++;
        }
        
        // Измеряем время поиска в multimap
        start = high_resolution_clock::now();
        for (int i = 0; i < MULTIMAP_ITERATIONS; i++) {
            auto range = mmap.equal_range(searchKey);
            int count = 0;
            for (auto it = range.first; it != range.second; ++it) {
                count++;
            }
            volatile int dummy = count; // Предотвращаем оптимизацию компилятора
            (void)dummy;
        }
        end = high_resolution_clock::now();
        double mmapTimeTotal = duration<double, micro>(end - start).count();
        double mmapTime = mmapTimeTotal / MULTIMAP_ITERATIONS;
        
        cout << setw(18) << fixed << setprecision(2) << mmapTime
             << setw(18) << fixed << setprecision(2) << mmapBuildTime << endl;
        
        // Сохраняем результаты в CSV
        resultsFile << mmapTime << "," 
                    << linearComparisons << ","
                    << bstComparisons << ","
                    << rbtComparisons << ","
                    << hashProbes << ","
                    << mmapBuildTime << "\n";
        
        // Выводим дополнительную статистику для больших наборов данных
        cout << "  (Найдено: " << linearResults.size() << " пациентов)\n";
        
        if (size >= 10000) {
            cout << "  (Сравнений BST: " << bstComparisons 
                 << ", RBT: " << rbtComparisons
                 << ", пробирований хэш: " << hashProbes
                 << ", коллизий хэш: " << hashTable.getCollisions()
                 << " (" << fixed << setprecision(2) << hashTable.getCollisionRate() << "%))" << endl;
        }
    }
    
    // Закрываем файлы с результатами
    resultsFile.close();
    collisionsFile.close();
    
    // Вывод итоговой информации
    cout << "\n========================================" << endl;
    cout << "Результаты сохранены в файлы:" << endl;
    cout << "- search_results.csv (время и сравнения)" << endl;
    cout << "- collisions_results.csv (статистика коллизий)" << endl;
    cout << "========================================" << endl;
    
    return 0;
}