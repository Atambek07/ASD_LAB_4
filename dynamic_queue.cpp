// Лабораторная работа №4. Динамическая связная очередь.
// Реализация очереди на односвязном списке с динамическим выделением памяти.
// Добавление выполняется в конец очереди (хвост), удаление — из начала (голова).
// Принцип работы: FIFO (First In — First Out).
//
// Каждый элемент имеет уникальный ключ типа int и значение (информационное
// поле). Ключ присваивается автоматически при добавлении, начинается с 1 и
// не повторяется в течение времени жизни очереди. Очистка не сбрасывает
// счётчик ключей.
//
// Управление очередью выполняется указателями Pbeg (начало / голова) и
// Pend (конец / хвост), а также счётчиком элементов count.

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

// Предварительное объявление функций ввода (определены ниже).
int readInt(const std::string& prompt);

// Узел (звено) очереди: информационное поле и связующее поле.
struct Queue {
    int key;         // уникальный ключ элемента
    int item;        // информационная часть (значение)
    Queue* next;     // ссылочная часть: адрес следующего элемента
};

// Сама очередь хранит указатели на голову и хвост, а также счётчик.
struct DynamicQueue {
    Queue* Pbeg;     // начало очереди (голова)
    Queue* Pend;     // конец очереди (хвост)
    int count;       // количество элементов
    int nextKey;     // следующий свободный уникальный ключ
};

// Инициализация пустой очереди: Pbeg == NULL, Pend == NULL, count == 0.
void init(DynamicQueue& q) {
    q.Pbeg = nullptr;
    q.Pend = nullptr;
    q.count = 0;
    q.nextKey = 1;
}

// Проверка очереди на пустоту (Pbeg == NULL).
bool isEmpty(const DynamicQueue& q) {
    return q.Pbeg == nullptr;
}

// Проверка, занят ли ключ: поиск по ключу во всех узлах очереди.
bool hasKey(const DynamicQueue& q, int key) {
    for (Queue* p = q.Pbeg; p != nullptr; p = p->next) {
        if (p->key == key) {
            return true;
        }
    }
    return false;
}

// Добавление нового элемента в конец очереди (Add / Enqueue).
// Ключ присваивается автоматически; возвращает назначенный ключ
// или 0, если ключовая последовательность исчерпана (маловероятно).
int push(DynamicQueue& q, int value) {
    if (q.nextKey <= 0) {
        return 0;
    }
    int assigned = q.nextKey;
    q.nextKey++;

    Queue* pv = new Queue;
    pv->key = assigned;
    pv->item = value;
    pv->next = nullptr;

    if (isEmpty(q)) {
        q.Pbeg = pv;
        q.Pend = pv;
    } else {
        q.Pend->next = pv;
        q.Pend = pv;
    }
    q.count++;
    return assigned;
}

// Удаление элемента из начала очереди (Del / Dequeue).
// Выдаёт ключ и значение удалённого элемента; false, если очередь пуста.
bool pop(DynamicQueue& q, int& key, int& value) {
    if (isEmpty(q)) {
        return false;
    }
    Queue* pv = q.Pbeg;
    key = pv->key;
    value = pv->item;
    q.Pbeg = pv->next;      // второй элемент становится первым
    if (q.Pbeg == nullptr) {
        q.Pend = nullptr;   // очередь опустела — и хвост обнуляем
    }
    delete pv;
    q.count--;
    return true;
}

// Просмотр очереди от начала к концу (Print).
void print(const DynamicQueue& q) {
    if (isEmpty(q)) {
        std::cout << "Очередь пуста.\n";
        return;
    }
    std::cout << "Голова -> ";
    for (Queue* p = q.Pbeg; p != nullptr; p = p->next) {
        std::cout << "[" << p->key << "] " << p->item;
        if (p->next != nullptr) {
            std::cout << " -> ";
        }
    }
    std::cout << " -> хвост\n";
}

// Поиск элемента по уникальному ключу.
// Возвращает значение и позицию (с единицы от головы).
bool findByKey(const DynamicQueue& q, int key, int& value, int& position) {
    int pos = 1;
    for (Queue* p = q.Pbeg; p != nullptr; p = p->next, ++pos) {
        if (p->key == key) {
            value = p->item;
            position = pos;
            return true;
        }
    }
    return false;
}

// Поиск позиции (индекса) по заданному значению.
// Возвращает позицию первого элемента с заданным значением или 0,
// если значение не найдено.
int positionByValue(const DynamicQueue& q, int value) {
    int pos = 1;
    for (Queue* p = q.Pbeg; p != nullptr; p = p->next, ++pos) {
        if (p->item == value) {
            return pos;
        }
    }
    return 0;
}

// Поиск максимального и минимального значений.
// Возвращает false, если очередь пуста.
bool minMax(const DynamicQueue& q, int& minimum, int& maximum) {
    if (isEmpty(q)) {
        return false;
    }
    minimum = q.Pbeg->item;
    maximum = q.Pbeg->item;
    for (Queue* p = q.Pbeg->next; p != nullptr; p = p->next) {
        if (p->item < minimum) {
            minimum = p->item;
        }
        if (p->item > maximum) {
            maximum = p->item;
        }
    }
    return true;
}

// Количество элементов в очереди (хранится в поле count).
int count(const DynamicQueue& q) {
    return q.count;
}

// Очистка очереди: освобождение памяти всех узлов.
void clear(DynamicQueue& q) {
    Queue* p = q.Pbeg;
    while (p != nullptr) {
        Queue* toDelete = p;
        p = p->next;
        delete toDelete;
    }
    q.Pbeg = nullptr;
    q.Pend = nullptr;
    q.count = 0;
}

// Полное уничтожение очереди (освобождение памяти).
void destroy(DynamicQueue& q) {
    clear(q);
}

// Ввод целого числа с защитой от некорректного ввода.
int readInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка: введите целое число.\n";
    }
}

// Вывод меню программы.
void printMenu() {
    std::cout << "\n========== ДИНАМИЧЕСКАЯ ОЧЕРЕДЬ ==========\n"
              << "1. Проверить, пуста ли очередь\n"
              << "2. Добавить элемент в конец очереди\n"
              << "3. Удалить элемент из начала очереди\n"
              << "4. Вывести очередь (от головы к хвосту)\n"
              << "5. Поиск по уникальному ключу\n"
              << "6. Поиск позиции по заданному значению\n"
              << "7. Максимальное и минимальное значения\n"
              << "8. Количество элементов\n"
              << "9. Очистить очередь\n"
              << "10. Уничтожить очередь\n"
              << "0. Выход\n"
              << "===========================================\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    DynamicQueue q;
    init(q);
    std::cout << "Очередь создана. Количество элементов: " << count(q) << "\n";

    int choice = -1;
    while (choice != 0) {
        printMenu();
        choice = readInt("Выберите пункт меню: ");

        switch (choice) {
        case 1:
            if (isEmpty(q)) {
                std::cout << "Очередь пуста.\n";
            } else {
                std::cout << "Очередь не пуста. Количество элементов: "
                          << count(q) << "\n";
            }
            break;

        case 2: {
            int value = readInt("Введите значение для добавления в конец: ");
            int assigned = push(q, value);
            if (assigned == 0) {
                std::cout << "Ошибка: не удалось назначить ключ.\n";
            } else {
                std::cout << "Элемент добавлен в конец очереди. Ключ: "
                          << assigned << ", значение: " << value << "\n";
            }
            break;
        }

        case 3: {
            int key = 0;
            int value = 0;
            if (pop(q, key, value)) {
                std::cout << "Удалён элемент из начала: ключ " << key
                          << ", значение " << value << "\n";
            } else {
                std::cout << "Ошибка: очередь пуста, удаление невозможно.\n";
            }
            break;
        }

        case 4:
            print(q);
            break;

        case 5: {
            int key = readInt("Введите уникальный ключ: ");
            int value = 0;
            int pos = 0;
            if (findByKey(q, key, value, pos)) {
                std::cout << "Ключ " << key << " найден: значение " << value
                          << ", позиция " << pos << "\n";
            } else {
                std::cout << "Элемент с ключом " << key << " не найден.\n";
            }
            break;
        }

        case 6: {
            int value = readInt("Введите значение для поиска: ");
            int pos = positionByValue(q, value);
            if (pos == 0) {
                std::cout << "Элементов со значением " << value
                          << " не найдено.\n";
            } else {
                std::cout << "Значение " << value << " найдено на позиции "
                          << pos << " (от головы).\n";
            }
            break;
        }

        case 7: {
            int minimum = 0;
            int maximum = 0;
            if (minMax(q, minimum, maximum)) {
                std::cout << "Минимальное значение: " << minimum
                          << ", максимальное значение: " << maximum << "\n";
            } else {
                std::cout << "Очередь пуста, значения не определены.\n";
            }
            break;
        }

        case 8:
            std::cout << "Количество элементов в очереди: " << count(q) << "\n";
            break;

        case 9:
            clear(q);
            std::cout << "Очередь очищена. Количество элементов: "
                      << count(q) << "\n";
            break;

        case 10:
            destroy(q);
            std::cout << "Очередь уничтожена. Количество элементов: "
                      << count(q) << "\n";
            break;

        case 0:
            std::cout << "Программа завершена.\n";
            break;

        default:
            std::cout << "Ошибка: пункта с таким номером нет.\n";
            break;
        }
    }

    return 0;
}
