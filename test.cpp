#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    

    int *A = new int[N];
    for (int i = 0; i < N; i++) {
        cin >> A[i]; 
    }
    
    int X;
    cin >> X;

    // 1. Сортировка пузырьком
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (A[j] > A[j + 1]) {
                int temp = A[j];
                A[j] = A[j + 1];
                A[j + 1] = temp;
            }
        }
    }

    // 2. Бинарный поиск максимального индекса
    int left = 0;
    int right = N - 1;
    int result = -1; // Если так и не найдем, выведется -1

    while (left <= right) {
        int mid = left + (right - left) / 2; // Вычисляем середину отрезка
        
        if (A[mid] == X) {
            result = mid;    // Запоминаем текущий индекс
            left = mid + 1;  // И продолжаем искать ПРАВЕЕ, вдруг есть еще такие же числа
        } 
        else if (A[mid] < X) {
            left = mid + 1;  // Искомое число больше, идем в правую половину
        } 
        else {
            result = A[mid];
            right = mid - 1; // Искомое число меньше, идем в левую половину
        }
    }

    cout << result << endl;
    delete[] A;
    
    return 0;
}