#include <iostream>
#include <fcntl.h>
#include <io.h>

// 1. Функция суммы элементов массива по указателям на начало и конец
int sumArray(int* begin, int* end) {
    int sum = 0;
    for (int* p = begin; p < end; ++p) {
        sum += *p;
    }
    return sum;
}

// 3. Функции суммы и разности
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }

// 4-5. Функция, возвращающая указатель на функцию в зависимости от char
int (*getOperation(char op))(int, int) {
    if (op == '+') {
        return add;
    }
    else if (op == '-') {
        return sub;
    }
    return nullptr;
}

int main() {
    // Переключаем stdout в режим UTF-16 — русский работает гарантированно
    _setmode(_fileno(stdout), _O_U16TEXT);

    // 2. Проверка суммы массива
    int arr[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    int n = sizeof(arr) / sizeof(arr[0]);
    std::wcout << L"Сумма элементов массива: " << sumArray(arr, arr + n) << std::endl;

    // 6. Проверка функции, возвращающей указатель на функцию
    char op = '+';
    int (*funcPtr)(int, int) = getOperation(op);
    if (funcPtr != nullptr) {
        int result = funcPtr(10, 5);
        std::wcout << L"10 " << op << L" 5 = " << result << std::endl;
    }

    op = '-';
    funcPtr = getOperation(op);
    if (funcPtr != nullptr) {
        int result = funcPtr(10, 5);
        std::wcout << L"10 " << op << L" 5 = " << result << std::endl;
    }

    // 7. Динамический указатель типа float
    float* dynamicFloat = new float(3.14f);

    // 8. Вывод в консоль и освобождение памяти
    std::wcout << L"Значение динамического float: " << *dynamicFloat << std::endl;
    delete dynamicFloat;
    dynamicFloat = nullptr;

    return 0;
}