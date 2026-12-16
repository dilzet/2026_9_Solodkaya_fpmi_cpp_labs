#include <iostream>
#include <random>

void printArray(const int arr[], int size) {
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << ' ';
    }
    std::cout << '\n';
}


bool inOTREZ(int value, int a, int b) {
    return value >= a && value <= b;
}


void moveOTREZToEnd(int arr[], int size, int a, int b) {
    int nextPosition = 0;

    for (int i = 0; i < size; ++i) {
        if (!inOTREZ(arr[i], a, b)) {
            int value = arr[i];

            for (int j = i; j > nextPosition; --j) {
                arr[j] = arr[j - 1];
            }

            arr[nextPosition] = value;
            ++nextPosition;
        }
    }
}

void Random(int* arr, int size, int left, int right, std::mt19937& generator) {
    std::uniform_int_distribution<int> distribution(left, right);
    for (int i = 0; i < size; ++i) {
        arr[i] = distribution(generator);
    }
}

int main() {
    std::setlocale(LC_ALL, "russian");

    int size = 0;
    char ch;
    std::mt19937 generator(1345366543);
    int* arr = nullptr; 

    std::cout << "Выберите способ заполнения массива:\n"
        << "h — вручную\n"
        << "r — случайными числами\n"
        << "Ваш выбор: ";
    std::cin >> ch;

    if (ch == 'h') {
        std::cout << "Введите количество элементов: ";
        std::cin >> size;
        if (size <= 0) {
            std::cout << "Ошибка: размер должен быть больше 0.\n";
            return 1;
        }
        arr = new int[size]; 

        int count = 0;
        std::cout << "Введите целые числа по одному.\n" << "Для завершения введите нечисловой символ, например x.\n";

        while (count < size) {
            std::cout << "Элемент " << count + 1 << ": ";

            if (std::cin >> arr[count]) {
                ++count;
            }
            else {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                break;
            }
        }
        size = count; // Обновление реального размера массы
    }
    else if (ch == 'r') {
        std::cout << "Сколько элементов? ";
        std::cin >> size;
        if (size <= 0) {
            std::cout << "Ошибка: размер должен быть больше 0.\n";
            return 1;
        }
        arr = new int[size]; // Выделение динамической памяти

        std::cout << "Введите максимальное и минимальное числа массива: ";
        int left;
        int right;
        std::cin >> left >> right;

        Random(arr, size, left, right, generator);

        std::cout << "Все " << size << " ячеек заполнены числами от " << left << " до " << right << ".\n";
    }
    else {
        std::cout << "Ошибка: выберите h или r.\n";
        return 1;
    }

    if (size == 0) {
        std::cout << "Массив пуст. Преобразование невозможно.\n";
        delete[] arr; 
        return 1;
    }

    std::cout << "\nИсходный массив (" << size << " элементов):\n";
    printArray(arr, size);

    int a;
    int b;
    std::cout << "Введите левую границу a отрезка: ";
    std::cin >> a;
    std::cout << "Введите правую границу b отрезка: ";
    std::cin >> b;

    if (a >= b) {
        std::cout << "Ошибка: a не должно быть больше или равно b.\n";
        delete[] arr; 
        return 1;
    }

    moveOTREZToEnd(arr, size, a, b);

    std::cout << "Массив после перемещения элементов отрезка ["
        << a << ", " << b << "] в конец:\n";
    printArray(arr, size);

    delete[] arr; 
    return 0;
}