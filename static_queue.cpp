// Лабораторная работа №4. Статическая очередь на основе массива.
// Программа содержит три независимые части (выбираются подменю):
//   1) простая статическая очередь (FIFO) на массиве фиксированной ёмкости;
//   2) кольцевая (циклическая) статическая очередь с индексами head/tail
//      по модулю размера массива;
//   3) сцепление (конкатенация) двух статических очередей.
//
// Очередь хранит элементы в массиве. Управление ведётся индексами головы и
// хвоста. Добавление в хвост, удаление из головы — FIFO.

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

const int MAX_SIZE = 10;   // ёмкость статических очередей

// Предварительное объявление функции ввода.
int readInt(const std::string& prompt);

// ---------------------------------------------------------------------------
// 1. ПРОСТАЯ СТАТИЧЕСКАЯ ОЧЕРЕДЬ
// ---------------------------------------------------------------------------
struct SElem {
    int key;
    int item;
};

struct StaticQueue {
    SElem data[MAX_SIZE];
    int head;       // индекс первого (головного) элемента
    int tail;       // индекс последнего (хвостового) элемента
    int count;      // количество элементов
    int nextKey;    // следующий свободный ключ
};

void sInit(StaticQueue& q) {
    q.head = 0;
    q.tail = -1;
    q.count = 0;
    q.nextKey = 1;
}

bool sEmpty(const StaticQueue& q) { return q.count == 0; }
bool sFull(const StaticQueue& q) { return q.count == MAX_SIZE; }
int sCount(const StaticQueue& q) { return q.count; }

// Добавление в конец (хвост). Возвращает ключ или 0 при переполнении.
int sPush(StaticQueue& q, int value) {
    if (sFull(q)) {
        return 0;
    }
    q.tail++;
    q.data[q.tail].key = q.nextKey++;
    q.data[q.tail].item = value;
    q.count++;
    return q.data[q.tail].key;
}

// Удаление из начала (головы). Возвращает false, если очередь пуста.
bool sPop(StaticQueue& q, int& key, int& value) {
    if (sEmpty(q)) {
        return false;
    }
    key = q.data[q.head].key;
    value = q.data[q.head].item;
    q.head++;
    q.count--;
    return true;
}

void sPrint(const StaticQueue& q) {
    if (sEmpty(q)) {
        std::cout << "Очередь пуста.\n";
        return;
    }
    std::cout << "Голова -> ";
    for (int i = 0; i < q.count; ++i) {
        int idx = q.head + i;
        std::cout << "[" << q.data[idx].key << "] " << q.data[idx].item;
        if (i < q.count - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << " -> хвост\n";
}

void sClear(StaticQueue& q) {
    q.head = 0;
    q.tail = -1;
    q.count = 0;
}

// Меню простой статической очереди.
void runSimple() {
    StaticQueue q;
    sInit(q);
    std::cout << "Статическая очередь создана. Ёмкость: " << MAX_SIZE << "\n";

    int choice;
    do {
        std::cout << "\n--- ПРОСТАЯ СТАТИЧЕСКАЯ ОЧЕРЕДЬ ---\n"
                  << "1. Проверить пустоту\n"
                  << "2. Добавить в конец\n"
                  << "3. Удалить из начала\n"
                  << "4. Вывести очередь\n"
                  << "5. Проверить переполнение\n"
                  << "6. Количество элементов\n"
                  << "7. Очистить очередь\n"
                  << "0. Назад\n";
        choice = readInt("Выберите пункт: ");

        switch (choice) {
        case 1:
            std::cout << (sEmpty(q) ? "Очередь пуста.\n"
                                    : "Очередь не пуста.\n");
            break;
        case 2: {
            int value = readInt("Введите значение: ");
            int key = sPush(q, value);
            if (key == 0) {
                std::cout << "Ошибка: очередь переполнена (ёмкость "
                          << MAX_SIZE << ").\n";
            } else {
                std::cout << "Элемент добавлен. Ключ: " << key << "\n";
            }
            break;
        }
        case 3: {
            int k = 0, v = 0;
            if (sPop(q, k, v)) {
                std::cout << "Удалён элемент: ключ " << k
                          << ", значение " << v << "\n";
            } else {
                std::cout << "Ошибка: очередь пуста.\n";
            }
            break;
        }
        case 4:
            sPrint(q);
            break;
        case 5:
            std::cout << (sFull(q) ? "Очередь полна.\n"
                                   : "Очередь не полна.\n");
            break;
        case 6:
            std::cout << "Количество элементов: " << sCount(q) << "\n";
            break;
        case 7:
            sClear(q);
            std::cout << "Очередь очищена.\n";
            break;
        case 0:
            break;
        default:
            std::cout << "Неверный пункт.\n";
        }
    } while (choice != 0);
}

// ---------------------------------------------------------------------------
// 2. КОЛЬЦЕВАЯ СТАТИЧЕСКАЯ ОЧЕРЕДЬ
// ---------------------------------------------------------------------------
struct RingStaticQueue {
    SElem data[MAX_SIZE];
    int head;
    int tail;
    int count;
    int nextKey;
};

void rInit(RingStaticQueue& q) { q.head = 0; q.tail = 0; q.count = 0; q.nextKey = 1; }
bool rEmpty(const RingStaticQueue& q) { return q.count == 0; }
bool rFull(const RingStaticQueue& q) { return q.count == MAX_SIZE; }

// Добавление в хвост с замыканием индексов по модулю MAX_SIZE.
int rPush(RingStaticQueue& q, int value) {
    if (rFull(q)) {
        return 0;
    }
    int assigned = q.nextKey++;
    q.data[q.tail].key = assigned;
    q.data[q.tail].item = value;
    q.tail = (q.tail + 1) % MAX_SIZE;
    q.count++;
    return assigned;
}

// Удаление из головы с замыканием индексов.
bool rPop(RingStaticQueue& q, int& key, int& value) {
    if (rEmpty(q)) {
        return false;
    }
    key = q.data[q.head].key;
    value = q.data[q.head].item;
    q.head = (q.head + 1) % MAX_SIZE;
    q.count--;
    return true;
}

void rPrint(const RingStaticQueue& q) {
    if (rEmpty(q)) {
        std::cout << "Очередь пуста.\n";
        return;
    }
    std::cout << "Голова -> ";
    for (int i = 0; i < q.count; ++i) {
        int idx = (q.head + i) % MAX_SIZE;
        std::cout << "[" << q.data[idx].key << "] " << q.data[idx].item;
        if (i < q.count - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << " -> хвост\n";
}

void rClear(RingStaticQueue& q) { q.head = 0; q.tail = 0; q.count = 0; }

// Меню кольцевой статической очереди.
void runRing() {
    RingStaticQueue q;
    rInit(q);
    std::cout << "Кольцевая статическая очередь создана. Ёмкость: "
              << MAX_SIZE << "\n";

    int choice;
    do {
        std::cout << "\n--- КОЛЬЦЕВАЯ СТАТИЧЕСКАЯ ОЧЕРЕДЬ ---\n"
                  << "1. Проверить пустоту\n"
                  << "2. Добавить в конец\n"
                  << "3. Удалить из начала\n"
                  << "4. Вывести очередь\n"
                  << "5. Проверить переполнение\n"
                  << "6. Количество элементов\n"
                  << "7. Очистить очередь\n"
                  << "0. Назад\n";
        choice = readInt("Выберите пункт: ");

        switch (choice) {
        case 1:
            std::cout << (rEmpty(q) ? "Очередь пуста.\n"
                                    : "Очередь не пуста.\n");
            break;
        case 2: {
            int value = readInt("Введите значение: ");
            int key = rPush(q, value);
            if (key == 0) {
                std::cout << "Ошибка: очередь переполнена.\n";
            } else {
                std::cout << "Элемент добавлен. Ключ: " << key << "\n";
            }
            break;
        }
        case 3: {
            int k = 0, v = 0;
            if (rPop(q, k, v)) {
                std::cout << "Удалён элемент: ключ " << k
                          << ", значение " << v << "\n";
            } else {
                std::cout << "Ошибка: очередь пуста.\n";
            }
            break;
        }
        case 4:
            rPrint(q);
            break;
        case 5:
            std::cout << (rFull(q) ? "Очередь полна.\n"
                                   : "Очередь не полна.\n");
            break;
        case 6:
            std::cout << "Количество элементов: " << q.count << "\n";
            break;
        case 7:
            rClear(q);
            std::cout << "Очередь очищена.\n";
            break;
        case 0:
            break;
        default:
            std::cout << "Неверный пункт.\n";
        }
    } while (choice != 0);
}

// ---------------------------------------------------------------------------
// 3. КОНКАТЕНАЦИЯ ДВУХ СТАТИЧЕСКИХ ОЧЕРЕДЕЙ
// ---------------------------------------------------------------------------
struct StaticQueue2 {
    SElem data[MAX_SIZE];
    int head;
    int tail;
    int count;
    int nextKey;
};

void t2Init(StaticQueue2& q) { q.head = 0; q.tail = -1; q.count = 0; q.nextKey = 1; }
bool t2Empty(const StaticQueue2& q) { return q.count == 0; }
bool t2Full(const StaticQueue2& q) { return q.count == MAX_SIZE; }

int t2Push(StaticQueue2& q, int value) {
    if (t2Full(q)) {
        return 0;
    }
    q.tail++;
    q.data[q.tail].key = q.nextKey++;
    q.data[q.tail].item = value;
    q.count++;
    return q.data[q.tail].key;
}

bool t2Pop(StaticQueue2& q, int& key, int& value) {
    if (t2Empty(q)) {
        return false;
    }
    key = q.data[q.head].key;
    value = q.data[q.head].item;
    q.head++;
    q.count--;
    return true;
}

void t2Print(const StaticQueue2& q, const char* name) {
    std::cout << name << ": ";
    if (t2Empty(q)) {
        std::cout << "пуста.\n";
        return;
    }
    std::cout << "Голова -> ";
    for (int i = 0; i < q.count; ++i) {
        int idx = q.head + i;
        std::cout << "[" << q.data[idx].key << "] " << q.data[idx].item;
        if (i < q.count - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << " -> хвост\n";
}

void t2Clear(StaticQueue2& q) { q.head = 0; q.tail = -1; q.count = 0; }

// Сцепление B в конец A (перенос: B опустошается).
void staticConcat(StaticQueue2& a, StaticQueue2& b) {
    while (!t2Empty(b)) {
        int k = 0, v = 0;
        t2Pop(b, k, v);
        if (t2Push(a, v) == 0) {
            std::cout << "Внимание: A переполнена, перенос прерван.\n";
            break;
        }
    }
}

// Меню конкатенации статических очередей.
void runStaticConcat() {
    StaticQueue2 a, b;
    t2Init(a);
    t2Init(b);
    std::cout << "Созданы две статические очереди A и B.\n";

    int choice;
    do {
        std::cout << "\n--- КОНКАТЕНАЦИЯ СТАТИЧЕСКИХ ОЧЕРЕДЕЙ ---\n"
                  << "1. Добавить в A\n"
                  << "2. Добавить в B\n"
                  << "3. Вывести A\n"
                  << "4. Вывести B\n"
                  << "5. Сцепить B в конец A\n"
                  << "6. Удалить из начала A\n"
                  << "7. Количество элементов в A и B\n"
                  << "8. Очистить обе очереди\n"
                  << "0. Назад\n";
        choice = readInt("Выберите пункт: ");

        switch (choice) {
        case 1: {
            int value = readInt("Введите значение для A: ");
            int key = t2Push(a, value);
            if (key == 0) {
                std::cout << "A переполнена.\n";
            } else {
                std::cout << "Добавлен ключ " << key << "\n";
            }
            break;
        }
        case 2: {
            int value = readInt("Введите значение для B: ");
            int key = t2Push(b, value);
            if (key == 0) {
                std::cout << "B переполнена.\n";
            } else {
                std::cout << "Добавлен ключ " << key << "\n";
            }
            break;
        }
        case 3:
            t2Print(a, "A");
            break;
        case 4:
            t2Print(b, "B");
            break;
        case 5:
            staticConcat(a, b);
            std::cout << "Выполнено сцепление B в конец A.\n";
            t2Print(a, "A");
            std::cout << "B теперь пуста.\n";
            break;
        case 6: {
            int k = 0, v = 0;
            if (t2Pop(a, k, v)) {
                std::cout << "Из A удалён элемент: ключ " << k
                          << ", значение " << v << "\n";
            } else {
                std::cout << "A пуста.\n";
            }
            break;
        }
        case 7:
            std::cout << "A: " << a.count << " элемент(ов), B: "
                      << b.count << " элемент(ов).\n";
            break;
        case 8:
            t2Clear(a);
            t2Clear(b);
            std::cout << "Очереди очищены.\n";
            break;
        case 0:
            break;
        default:
            std::cout << "Неверный пункт.\n";
        }
    } while (choice != 0);
}

// ---------------------------------------------------------------------------
// Общее меню статических очередей
// ---------------------------------------------------------------------------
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

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    int choice;
    do {
        std::cout << "\n=== СТАТИЧЕСКИЕ ОЧЕРЕДИ ===\n"
                  << "1. Простая статическая очередь\n"
                  << "2. Кольцевая статическая очередь\n"
                  << "3. Конкатенация двух статических очередей\n"
                  << "0. Выход\n";
        choice = readInt("Выберите раздел: ");

        switch (choice) {
        case 1:
            runSimple();
            break;
        case 2:
            runRing();
            break;
        case 3:
            runStaticConcat();
            break;
        case 0:
            std::cout << "Программа завершена.\n";
            break;
        default:
            std::cout << "Неверный пункт.\n";
        }
    } while (choice != 0);

    return 0;
}
