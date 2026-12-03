// Лабораторная работа №4. Самостоятельная работа.
// Программа содержит три независимые части (выбираются подменю):
//   1) кольцевая (циклическая) динамическая очередь на односвязном списке;
//   2) сцепление (конкатенация) двух динамических очередей;
//   3) приоритетная динамическая очередь (извлечение по наибольшему приоритету).
//
// PS: в кольцевой очереди последний узел ссылается на первый (замкнутый круг),
// что позволяет многократно переиспользовать освободившиеся позиции.

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

// Предварительные объявления функций ввода.
int readInt(const std::string& prompt);

// ---------------------------------------------------------------------------
// 1. КОЛЬЦЕВАЯ ДИНАМИЧЕСКАЯ ОЧЕРЕДЬ
// ---------------------------------------------------------------------------
struct CirNode {
    int key;         // уникальный ключ
    int item;        // значение
    CirNode* next;   // ссылка на следующий узел (в кольце — никогда не NULL)
};

struct CircularQueue {
    CirNode* Pend;   // указатель на последний (хвостовой) узел;
                    // его next указывает на голову
    int count;      // количество элементов
    int nextKey;    // следующий свободный ключ
};

void cqInit(CircularQueue& q) {
    q.Pend = nullptr;
    q.count = 0;
    q.nextKey = 1;
}

bool cqIsEmpty(const CircularQueue& q) {
    return q.Pend == nullptr;
}

// Добавление в конец кольцевой очереди.
void cqPush(CircularQueue& q, int value) {
    CirNode* pv = new CirNode;
    pv->key = q.nextKey;
    q.nextKey++;
    pv->item = value;

    if (cqIsEmpty(q)) {
        pv->next = pv;          // единственный узел замыкается сам на себя
        q.Pend = pv;
    } else {
        pv->next = q.Pend->next; // новый узел указывает на голову
        q.Pend->next = pv;       // старый хвост указывает на новый узел
        q.Pend = pv;             // хвост перемещается
    }
    q.count++;
}

// Удаление из начала кольцевой очереди.
bool cqPop(CircularQueue& q, int& key, int& value) {
    if (cqIsEmpty(q)) {
        return false;
    }
    CirNode* head = q.Pend->next;   // голова кольца
    key = head->key;
    value = head->item;

    if (q.Pend == head) {           // в кольце только один узел
        q.Pend = nullptr;
        delete head;
    } else {
        q.Pend->next = head->next;  // исключаем голову из кольца
        delete head;
    }
    q.count--;
    return true;
}

// Просмотр кольцевой очереди, начиная с головы.
void cqPrint(const CircularQueue& q) {
    if (cqIsEmpty(q)) {
        std::cout << "Очередь пуста.\n";
        return;
    }
    CirNode* p = q.Pend->next;   // голова
    std::cout << "Голова -> ";
    for (int i = 0; i < q.count; ++i, p = p->next) {
        std::cout << "[" << p->key << "] " << p->item;
        if (i < q.count - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << " -> хвост (замыкание на голову)\n";
}

void cqClear(CircularQueue& q) {
    while (!cqIsEmpty(q)) {
        int k = 0, v = 0;
        cqPop(q, k, v);
    }
}

// Главное меню кольцевой очереди.
void runCircular() {
    CircularQueue q;
    cqInit(q);
    std::cout << "Кольцевая очередь создана. Количество: " << q.count << "\n";

    int choice;
    do {
        std::cout << "\n--- КОЛЬЦЕВАЯ ОЧЕРЕДЬ ---\n"
                  << "1. Проверить пустоту\n"
                  << "2. Добавить в конец\n"
                  << "3. Удалить из начала\n"
                  << "4. Вывести очередь\n"
                  << "5. Количество элементов\n"
                  << "6. Очистить очередь\n"
                  << "0. Назад\n";
        choice = readInt("Выберите пункт: ");

        switch (choice) {
        case 1:
            std::cout << (cqIsEmpty(q) ? "Очередь пуста.\n"
                                       : "Очередь не пуста.\n");
            break;
        case 2: {
            int value = readInt("Введите значение: ");
            cqPush(q, value);
            std::cout << "Элемент добавлен.\n";
            break;
        }
        case 3: {
            int k = 0, v = 0;
            if (cqPop(q, k, v)) {
                std::cout << "Удалён элемент: ключ " << k
                          << ", значение " << v << "\n";
            } else {
                std::cout << "Очередь пуста.\n";
            }
            break;
        }
        case 4:
            cqPrint(q);
            break;
        case 5:
            std::cout << "Количество элементов: " << q.count << "\n";
            break;
        case 6:
            cqClear(q);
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
// 2. СЦЕПЛЕНИЕ (КОНКАТЕНАЦИЯ) ДВУХ ДИНАМИЧЕСКИХ ОЧЕРЕДЕЙ
// ---------------------------------------------------------------------------
struct ConNode {
    int key;
    int item;
    ConNode* next;
};

struct ConQueue {
    ConNode* Pbeg;
    ConNode* Pend;
    int count;
    int nextKey;
};

void cq2Init(ConQueue& q) { q.Pbeg = nullptr; q.Pend = nullptr; q.count = 0; q.nextKey = 1; }
bool cq2Empty(const ConQueue& q) { return q.Pbeg == nullptr; }

int cq2Push(ConQueue& q, int value) {
    ConNode* pv = new ConNode;
    pv->key = q.nextKey++;
    pv->item = value;
    pv->next = nullptr;
    if (cq2Empty(q)) {
        q.Pbeg = pv;
        q.Pend = pv;
    } else {
        q.Pend->next = pv;
        q.Pend = pv;
    }
    q.count++;
    return pv->key;
}

bool cq2Pop(ConQueue& q, int& key, int& value) {
    if (cq2Empty(q)) {
        return false;
    }
    ConNode* pv = q.Pbeg;
    key = pv->key;
    value = pv->item;
    q.Pbeg = pv->next;
    if (q.Pbeg == nullptr) {
        q.Pend = nullptr;
    }
    delete pv;
    q.count--;
    return true;
}

void cq2Print(const ConQueue& q) {
    if (cq2Empty(q)) {
        std::cout << "Очередь пуста.\n";
        return;
    }
    std::cout << "Голова -> ";
    for (ConNode* p = q.Pbeg; p != nullptr; p = p->next) {
        std::cout << "[" << p->key << "] " << p->item;
        if (p->next != nullptr) {
            std::cout << " -> ";
        }
    }
    std::cout << " -> хвост\n";
}

void cq2Clear(ConQueue& q) {
    while (!cq2Empty(q)) {
        int k = 0, v = 0;
        cq2Pop(q, k, v);
    }
}

// Перенос всех элементов b в конец a. Отсюда просто.
// Здесь выполняется именно перенос (вторая очередь опустошается).
void concat(ConQueue& a, ConQueue& b) {
    while (!cq2Empty(b)) {
        int k = 0, v = 0;
        cq2Pop(b, k, v);
        cq2Push(a, v);
    }
}

// Меню конкатенации двух очередей.
void runConcat() {
    ConQueue a, b;
    cq2Init(a);
    cq2Init(b);
    std::cout << "Созданы две очереди A и B для сцепления.\n";

    int choice;
    do {
        std::cout << "\n--- КОНКАТЕНАЦИЯ ДВУХ ОЧЕРЕДЕЙ ---\n"
                  << "1. Добавить элемент в A\n"
                  << "2. Добавить элемент в B\n"
                  << "3. Вывести A\n"
                  << "4. Вывести B\n"
                  << "5. Сцепить B в конец A (concat)\n"
                  << "6. Удалить из начала A\n"
                  << "7. Количество элементов в A и B\n"
                  << "8. Очистить A и B\n"
                  << "0. Назад\n";
        choice = readInt("Выберите пункт: ");

        switch (choice) {
        case 1: {
            int value = readInt("Введите значение для A: ");
            std::cout << "Добавлен ключ " << cq2Push(a, value) << "\n";
            break;
        }
        case 2: {
            int value = readInt("Введите значение для B: ");
            std::cout << "Добавлен ключ " << cq2Push(b, value) << "\n";
            break;
        }
        case 3:
            std::cout << "A: ";
            cq2Print(a);
            break;
        case 4:
            std::cout << "B: ";
            cq2Print(b);
            break;
        case 5:
            concat(a, b);
            std::cout << "Выполнено сцепление B в конец A.\n"
                      << "A: ";
            cq2Print(a);
            std::cout << "B теперь пуста.\n";
            break;
        case 6: {
            int k = 0, v = 0;
            if (cq2Pop(a, k, v)) {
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
            cq2Clear(a);
            cq2Clear(b);
            std::cout << "Обе очереди очищены.\n";
            break;
        case 0:
            break;
        default:
            std::cout << "Неверный пункт.\n";
        }
    } while (choice != 0);
}

// ---------------------------------------------------------------------------
// 3. ПРИОРИТЕТНАЯ ДИНАМИЧЕСКАЯ ОЧЕРЕДЬ
// ---------------------------------------------------------------------------
struct PriNode {
    int key;        // уникальный ключ
    int item;       // значение
    int priority;   // приоритет (большее число — выше приоритет)
    PriNode* next;
};

struct PriorityQueue {
    PriNode* Pbeg;
    PriNode* Pend;
    int count;
    int nextKey;
};

void pqInit(PriorityQueue& q) { q.Pbeg = nullptr; q.Pend = nullptr; q.count = 0; q.nextKey = 1; }
bool pqEmpty(const PriorityQueue& q) { return q.Pbeg == nullptr; }

// Добавление в конец (вставка не сортирует; приоритет учитывается при выборке).
void pqPush(PriorityQueue& q, int value, int priority) {
    PriNode* pv = new PriNode;
    pv->key = q.nextKey++;
    pv->item = value;
    pv->priority = priority;
    pv->next = nullptr;
    if (pqEmpty(q)) {
        q.Pbeg = pv;
        q.Pend = pv;
    } else {
        q.Pend->next = pv;
        q.Pend = pv;
    }
    q.count++;
}

// Поиск узла с максимальным приоритетом.
PriNode* pqFindMax(const PriorityQueue& q) {
    if (pqEmpty(q)) {
        return nullptr;
    }
    PriNode* best = q.Pbeg;
    for (PriNode* p = q.Pbeg->next; p != nullptr; p = p->next) {
        if (p->priority > best->priority) {
            best = p;
        }
    }
    return best;
}

// Извлечение элемента с наибольшим приоритетом.
bool pqPopMax(PriorityQueue& q, int& key, int& value, int& priority) {
    if (pqEmpty(q)) {
        return false;
    }
    PriNode* target = pqFindMax(q);
    key = target->key;
    value = target->item;
    priority = target->priority;

    if (target == q.Pbeg) {
        q.Pbeg = target->next;
        if (q.Pbeg == nullptr) {
            q.Pend = nullptr;
        }
    } else {
        PriNode* p = q.Pbeg;
        while (p->next != target) {
            p = p->next;
        }
        p->next = target->next;
        if (target == q.Pend) {
            q.Pend = p;
        }
    }
    delete target;
    q.count--;
    return true;
}

void pqPrint(const PriorityQueue& q) {
    if (pqEmpty(q)) {
        std::cout << "Очередь пуста.\n";
        return;
    }
    std::cout << "Голова -> ";
    for (PriNode* p = q.Pbeg; p != nullptr; p = p->next) {
        std::cout << "[ключ " << p->key << ": " << p->item
                  << ", пр. " << p->priority << "]";
        if (p->next != nullptr) {
            std::cout << " -> ";
        }
    }
    std::cout << " -> хвост\n";
}

void pqClear(PriorityQueue& q) {
    while (!pqEmpty(q)) {
        PriNode* p = q.Pbeg;
        q.Pbeg = p->next;
        if (q.Pbeg == nullptr) {
            q.Pend = nullptr;
        }
        delete p;
        q.count--;
    }
}

// Меню приоритетной очереди.
void runPriority() {
    PriorityQueue q;
    pqInit(q);
    std::cout << "Приоритетная очередь создана.\n";

    int choice;
    do {
        std::cout << "\n--- ПРИОРИТЕТНАЯ ОЧЕРЕДЬ ---\n"
                  << "1. Добавить элемент (значение + приоритет)\n"
                  << "2. Извлечь элемент с НАИБОЛЬШИМ приоритетом\n"
                  << "3. Вывести очередь\n"
                  << "4. Количество элементов\n"
                  << "5. Очистить очередь\n"
                  << "0. Назад\n";
        choice = readInt("Выберите пункт: ");

        switch (choice) {
        case 1: {
            int value = readInt("Введите значение: ");
            int priority = readInt("Введите приоритет (целое число): ");
            pqPush(q, value, priority);
            std::cout << "Элемент добавлен.\n";
            break;
        }
        case 2: {
            int k = 0, v = 0, pr = 0;
            if (pqPopMax(q, k, v, pr)) {
                std::cout << "Извлечён элемент: ключ " << k
                          << ", значение " << v
                          << ", приоритет " << pr << "\n";
            } else {
                std::cout << "Очередь пуста.\n";
            }
            break;
        }
        case 3:
            pqPrint(q);
            break;
        case 4:
            std::cout << "Количество элементов: " << q.count << "\n";
            break;
        case 5:
            pqClear(q);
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
// Общее меню самостоятельной работы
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
        std::cout << "\n=== САМОСТОЯТЕЛЬНАЯ РАБОТА: ОЧЕРЕДИ ===\n"
                  << "1. Кольцевая динамическая очередь\n"
                  << "2. Конкатенация двух динамических очередей\n"
                  << "3. Приоритетная динамическая очередь\n"
                  << "0. Выход\n";
        choice = readInt("Выберите раздел: ");

        switch (choice) {
        case 1:
            runCircular();
            break;
        case 2:
            runConcat();
            break;
        case 3:
            runPriority();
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
