// Преобразовать массив целых таким образом, чтобы элементы, принадлежащие 
// отрезку [a,b] (числа a и b вводятся с клавиатуры), 
// располагались после всех остальных. Порядок следования элементов не изменять.


#include <iostream>
#include <random>


const int MAX = 1000;

int readArray(int arr[], int c) {
    int count = 0;

    std::cout << "Введите целые числа по одному.\n" << "Для завершения введите нечисловой символ, например x.\n";

    while (count < c) {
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

    if (count == c) {
        std::cout << "Достигнута вместимость массива: " << c << " элементов.\n";
    }

    return count;
}



void Random(int* arr, int size, int left, int right, std::mt19937& generator) {
    std::uniform_int_distribution<int> distribution(left, right);

    for (int i = 0; i < size; ++i) {
        arr[i] = distribution(generator);
    }
}


void printArray(const int arr[], int size) {
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << ' ';
    }

    std::cout << '\n';
}


bool inRange(int value, int a, int b) {
    return value >= a && value <= b;
}



void moveRangeToEnd(int arr[], int size, int a, int b) {
    int nextPosition = 0;

    for (int i = 0; i < size; ++i) {
        if (!inRange(arr[i], a, b)) {
            int value = arr[i];

            for (int j = i; j > nextPosition; --j) {
                arr[j] = arr[j - 1];
            }

            arr[nextPosition] = value;
            ++nextPosition;
        }
    }
}



int main() {
    std::setlocale(LC_ALL, "russian");

    int arr[MAX];
    int size = 0;
    char ch;
    std::mt19937 generator(1345366543);

    std::cout << "Выберите способ заполнения массива:\n"
        << "h — вручную\n"
        << "r — случайными числами\n"
        << "Ваш выбор: ";
    std::cin >> ch;

    if (ch == 'h') {
        size = readArray(arr, MAX);
    }
    else if (ch == 'r') {
        std::cout << "Сколько элементов? ";
        std::cin >> size;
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
        return 1;
    }

    moveRangeToEnd(arr, size, a, b);

    std::cout << "Массив после перемещения элементов отрезка ["
        << a << ", " << b << "] в конец:\n";
    printArray(arr, size);

    return 0;
}


