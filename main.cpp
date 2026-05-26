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

class Patient {
private:
    string fullName;
    string department;
    string diagnosis;
    int roomNumber;

public:
    Patient() : fullName(""), department(""), diagnosis(""), roomNumber(0) {}
    
    Patient(const string& name, const string& dept, const string& diag, int room)
        : fullName(name), department(dept), diagnosis(diag), roomNumber(room) {}

    string getFullName() const { return fullName; }
    string getDepartment() const { return department; }
    string getDiagnosis() const { return diagnosis; }
    int getRoomNumber() const { return roomNumber; }
    string getKey() const { return department; }
    
    bool operator<(const Patient& other) const {
        return department < other.department;
    }
};

//ЛИНЕЙНЫЙ ПОИСК
vector<Patient> linearSearch(const vector<Patient>& arr, const string& key) {
    vector<Patient> results;
    for (const auto& patient : arr) {
        if (patient.getKey() == key) {
            results.push_back(patient);
        }
    }
    return results;
}

//БИНАРНОЕ ДЕРЕВО
struct BSTNode {
    Patient data;
    BSTNode* left;
    BSTNode* right;
    BSTNode(const Patient& p) : data(p), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    BSTNode* root;
    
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
    
    void search(BSTNode* node, const string& key, vector<Patient>& results, int& comparisons) {
        if (!node) return;
        comparisons++;
        search(node->left, key, results, comparisons);
        if (node->data.getKey() == key)
            results.push_back(node->data);
        search(node->right, key, results, comparisons);
    }
    
    void clear(BSTNode* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }
    
public:
    BinarySearchTree() : root(nullptr) {}
    ~BinarySearchTree() { clear(root); }
    
    void build(const vector<Patient>& patients) {
        for (const auto& p : patients)
            insert(root, p);
    }
    
    vector<Patient> find(const string& key, int& comparisons) {
        vector<Patient> results;
        comparisons = 0;
        search(root, key, results, comparisons);
        return results;
    }
};

//КРАСНО-ЧЕРНОЕ ДЕРЕВО
enum Color { RED, BLACK };

struct RBNode {
    Patient data;
    RBNode* left;
    RBNode* right;
    RBNode* parent;
    Color color;
    
    RBNode(const Patient& p) : data(p), left(nullptr), right(nullptr), 
                                parent(nullptr), color(RED) {}
};

class RedBlackTree {
private:
    RBNode* root;
    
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
    
    void search(RBNode* node, const string& key, vector<Patient>& results, int& comparisons) {
        if (!node) return;
        comparisons++;
        search(node->left, key, results, comparisons);
        if (node->data.getKey() == key)
            results.push_back(node->data);
        search(node->right, key, results, comparisons);
    }
    
    void clear(RBNode* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }
    
public:
    RedBlackTree() : root(nullptr) {}
    ~RedBlackTree() { clear(root); }
    
    void build(const vector<Patient>& patients) {
        for (const auto& p : patients)
            insert(root, nullptr, p);
    }
    
    vector<Patient> find(const string& key, int& comparisons) {
        vector<Patient> results;
        comparisons = 0;
        search(root, key, results, comparisons);
        return results;
    }
};

// ==================== ПРАВИЛЬНАЯ ХЭШ-ТАБЛИЦА (метод цепочек) ====================
class HashTable {
private:
    vector<vector<Patient>> table;
    int collisions;
    int totalInsertions;
    
    // Хэш-функция для строк
    size_t hashFunction(const string& key) const {
        size_t hash = 5381; // djb2 hash
        for (char c : key) {
            hash = ((hash << 5) + hash) + c;
        }
        return hash % table.size();
    }
    
public:
    // Размер таблицы = количество уникальных ключей * 2 (8 * 2 = 16, берем простое число 17)
    HashTable(int tableSize = 17) : table(tableSize), collisions(0), totalInsertions(0) {}
    
    void insert(const Patient& patient) {
        size_t index = hashFunction(patient.getKey());
        
        // Если в корзине уже есть элементы - это коллизия
        if (!table[index].empty()) {
            collisions++;
        }
        
        table[index].push_back(patient);
        totalInsertions++;
    }
    
    void build(const vector<Patient>& patients) {
        for (const auto& p : patients) {
            insert(p);
        }
    }
    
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
    
    int getCollisions() const { return collisions; }
    double getCollisionRate() const { 
        return totalInsertions == 0 ? 0.0 : (double)collisions / totalInsertions * 100.0;
    }
};

// ==================== ЧТЕНИЕ CSV ====================
vector<Patient> readFromCSV(const string& filename) {
    vector<Patient> patients;
    ifstream file(filename);
    
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        return patients;
    }
    
    string line;
    getline(file, line);
    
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
            cerr << "Ошибка парсинга: " << line << endl;
        }
    }
    
    file.close();
    return patients;
}

// ==================== MAIN ====================
int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "========================================" << endl;
    cout << "    АНАЛИЗ АЛГОРИТМОВ ПОИСКА" << endl;
    cout << "    Ключ поиска: ОТДЕЛЕНИЕ" << endl;
    cout << "========================================" << endl;
    
    vector<int> sizes = {100, 500, 1000, 5000, 10000, 50000, 100000};
    string searchKey = "Кардиология";
    const int SEARCH_ITERATIONS = 100;
    const int MULTIMAP_ITERATIONS = 10000;
    
    ofstream resultsFile("search_results.csv");
    ofstream collisionsFile("collisions_results.csv");
    
    resultsFile << "Размер,Линейный_мкс,Бинарное_дерево_мкс,Красно_черное_мкс,Хэш_таблица_мкс,Multimap_мкс,"
                << "Линейный_сравнений,BST_сравнений,RBT_сравнений,Хэш_пробирований,Multimap_построение_мкс\n";
    collisionsFile << "Размер,Коллизии_хэш,Процент_коллизий\n";
    
    cout << "\n" << left << setw(12) << "Размер"
         << right << setw(18) << "Линейный(мкс)"
         << setw(18) << "BST(мкс)"
         << setw(18) << "RBT(мкс)"
         << setw(18) << "Хэш(мкс)"
         << setw(18) << "multimap(мкс)"
         << setw(18) << "Multimap_постр" << endl;
    cout << string(125, '-') << endl;
    
    for (int size : sizes) {
        string filename = "data/patients_" + to_string(size) + ".csv";
        vector<Patient> data = readFromCSV(filename);
        
        if (data.empty()) {
            cerr << "Пропуск размера " << size << ": файл не найден" << endl;
            continue;
        }
        
        cout << left << setw(12) << size;
        resultsFile << size << ",";
        
        // 1. ЛИНЕЙНЫЙ ПОИСК
        auto start = high_resolution_clock::now();
        vector<Patient> linearResults = linearSearch(data, searchKey);
        auto end = high_resolution_clock::now();
        double linearTime = duration<double, micro>(end - start).count();
        int linearComparisons = data.size();
        
        cout << right << setw(18) << fixed << setprecision(2) << linearTime;
        resultsFile << linearTime << ",";
        
        // 2. БИНАРНОЕ ДЕРЕВО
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
        
        // 3. КРАСНО-ЧЕРНОЕ ДЕРЕВО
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
        
        // 4. ПРАВИЛЬНАЯ ХЭШ-ТАБЛИЦА (метод цепочек)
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
        
        collisionsFile << size << "," << hashTable.getCollisions() 
                      << "," << fixed << setprecision(2) << hashTable.getCollisionRate() << "\n";
        
        // 5. STD::MULTIMAP
        start = high_resolution_clock::now();
        multimap<string, Patient> mmap;
        for (const auto& p : data) {
            mmap.insert({p.getKey(), p});
        }
        end = high_resolution_clock::now();
        double mmapBuildTime = duration<double, micro>(end - start).count();
        
        // Прогрев кэша
        auto warmup = mmap.equal_range(searchKey);
        volatile int warmupCount = 0;
        for (auto it = warmup.first; it != warmup.second; ++it) {
            warmupCount++;
        }
        
        start = high_resolution_clock::now();
        for (int i = 0; i < MULTIMAP_ITERATIONS; i++) {
            auto range = mmap.equal_range(searchKey);
            int count = 0;
            for (auto it = range.first; it != range.second; ++it) {
                count++;
            }
            volatile int dummy = count;
            (void)dummy;
        }
        end = high_resolution_clock::now();
        double mmapTimeTotal = duration<double, micro>(end - start).count();
        double mmapTime = mmapTimeTotal / MULTIMAP_ITERATIONS;
        
        cout << setw(18) << fixed << setprecision(2) << mmapTime
             << setw(18) << fixed << setprecision(2) << mmapBuildTime << endl;
        
        resultsFile << mmapTime << "," 
                    << linearComparisons << ","
                    << bstComparisons << ","
                    << rbtComparisons << ","
                    << hashProbes << ","
                    << mmapBuildTime << "\n";
        
        cout << "  (Найдено: " << linearResults.size() << " пациентов)\n";
        
        if (size >= 10000) {
            cout << "  (Сравнений BST: " << bstComparisons 
                 << ", RBT: " << rbtComparisons
                 << ", пробирований хэш: " << hashProbes
                 << ", коллизий хэш: " << hashTable.getCollisions()
                 << " (" << fixed << setprecision(2) << hashTable.getCollisionRate() << "%))" << endl;
        }
    }
    
    resultsFile.close();
    collisionsFile.close();
    
    cout << "\n========================================" << endl;
    cout << "Результаты сохранены" << endl;
    cout << "========================================" << endl;
    
    return 0;
}