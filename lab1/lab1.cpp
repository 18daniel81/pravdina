#include <iostream>


using namespace std;

int main() {
    srand(time(NULL));
    
    // динамический массив
    int n;
    cout << "Размер: ";
    cin >> n;

    int* arr = new int[n];
    delete[] arr;
    
    // генератор случайных чисел
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
        cout << arr[i] << " ";
    }
    cout << endl;
    
    // среднее положительных
    int sum = 0;
    int count = 0;
    
    for (int i = 0; i < n; i++) {
        if (arr[i] > 0) {
            sum = sum + arr[i];
            count++;
        }
    }

    //результат
    if (count > 0) {
        cout << "Среднее = " << (double)sum / count << endl;
    } else {
        cout << "Нет положительных!" << endl;
    }
    
    return 0;
}