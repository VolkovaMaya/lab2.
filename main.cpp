#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;

void bubbleSort(int *arr, int *arrS, const int &N){
    for (int i=0; i<N; i++){
        arrS[i] = arr[i];
    }
    for(int i=0; i<N-1; i++){
        for(int j=0; j<N-i-1; j++){
            if(arrS[j] > arrS[j+1])
                swap(arrS[j], arrS[j+1]);
        }
    }
 }

 void shakerSort(int *arr, int *arrS, const int &N){
    for (int i=0; i<N; i++){
        arrS[i] = arr[i];
    }
    int left = 0, right = N-1;
    bool swaped = true;
    while(swaped){
        swaped = false;
        for(int i=left; i<right; i++){
            if(arrS[i] > arrS[i+1]){
                swap(arrS[i], arrS[i+1]);
                swaped = true;
            }
        }
        if (!swaped)
            break;
        swaped = false;
        right --;
        for(int i=right; i>left; i--){
            if(arrS[i] < arrS[i-1]){
                swap(arrS[i], arrS[i-1]);
                swaped = true;
            }
        }
        left++;
    }
 }

 void selectionSort(int *arr, int *arrS, const int &N){
     for (int i=0; i<N; i++){
        arrS[i] = arr[i];
    }
    for(int i=0; i<N-1; i++){
        int indexMinElement = i;
        for(int j=i+1; j<N; j++){
            if(arrS[j] < arrS[indexMinElement])
                arrS[indexMinElement] = arrS[j];
        }
        swap(arrS[indexMinElement], arrS[i]);
    }
 }

 void gnomeSort(int *arr, int *arrS, const int &N){
    for (int i=0; i<N; i++){
        arrS[i] = arr[i];
    }
    int i = 0;
    while(i<N){
        if(i==0 || arrS[i-1] <= arrS[i])
            i++;
        else{
            swap(arrS[i], arrS[i-1]);
            i--;
        }
    }
 }

 void quickSort(int *arr, int *arrS, int start, int end){
    for (int i=0; i<end+1; i++){
        arrS[i] = arr[i];
    }
    if (start >= end)
        return;
    int left = start, right = end;
    int mid = arr[(left + right) / 2];
    while (left <= right) {
        while (arr[left] < mid) left++;
        while (arr[right] > mid) right--;

        if (left <= right) {
            std::swap(arr[left], arr[right]);
            left++;
            right--;
        }
    }
    if (start < right)
        quickSort(arr, arrS, start, right);
    if (left < end)
        quickSort(arr, arrS, left, end);
}

 pair<int, int> sortedArrayBinarySearch(int arr[], int value, int start, int end){
    if (end >= start){
        int mid = start + (end - start) / 2;
        if (arr[mid] == value){
            int left = mid, right = mid;
            while((arr[left-1] == value) && (left > start))
                left--;
            while((arr[right+1] == value) && (right < end))
                right++;
            return {left, right};
        }
        if (arr[mid] > value){
            return sortedArrayBinarySearch(arr, value, start, mid - 1);
        }
        return sortedArrayBinarySearch(arr, value, mid + 1, end);
    }
    return {-1, -1};
}

int* unsortedArrayBinarySearch(int arr[], int value, const int N, int &count){
    count = 0;
    for(int i=0; i<N; i++){
        if(arr[i] == value)
            count++;
    }
    int* arrOfIndexes = new int[count];
    int index=0;
        for(int i=0; i<N; i++){
            if(arr[i] == value){
                arrOfIndexes[index] = i;
                index++;
            }
        }
    return arrOfIndexes;
}
int numberAreSmaller (int arrS[], int value, const int N){
    int count = 0, left = 0, right = N-1;
    while (right >= left){
        int mid = left + (right - left) / 2;
        if (arrS[mid] < value){
            left = mid+1;
            count = mid+1;
        }
        else
             right = mid-1;
    }
    return count;
}

int numberAreBigger (int arrS[], int value, const int N){
    int count = 0, left = 0, right = N-1;
    while (right >= left){
        int mid = left + (right - left) / 2;
        if (arrS[mid] <= value){
            left = mid+1;
        }
        else{
             right = mid-1;
             count = N-mid;
        }
    }
    return count;
}

bool binarySearch(int arr[], int value, int start, int end){
    if (end >= start){
        int mid = start + (end - start) / 2;
        if (arr[mid] == value){
            return true;
        }
        if (arr[mid] > value) {
            return binarySearch(arr, value, start, mid - 1);
        }
        return binarySearch(arr, value, mid + 1, end);
    }
    return false;
}

int main()
{
    setlocale(0, "");
    const int N = 100, leftBorder = -99, rightBorder = 99;
    int arr[N], arrSorted[N], choice;
    steady_clock::time_point start, end;
    for (int i=0; i<N; i++){
        arr[i] = rand() % (rightBorder - leftBorder + 1) + leftBorder;
    }
    cout << "Исходный массив:\n";
    for (int i=0; i<N; i++){
        cout << arr[i] << ' ';
    }
    cout << "\n\n";

    cout << "Выберите операцию:\n"
                "1 - отсортировать массив, используя пузырьковую сортировку\n"
                "2 - отсортировать массив, используя шейкерную сортировку\n"
                "3 - отсортировать массив, используя сортировку выбором\n"
                "4 - отсортировать массив, используя гномью сортировку\n"
                "5 - отсортировать массив, используя быструю сортировку (квиксорт)\n\n";
    cin >> choice;
    do{
        switch(choice){
            case 1:{
                start = steady_clock::now();
                bubbleSort(arr, arrSorted, N);
                end = steady_clock::now();
                cout << "Отсортированный массив:\n";
                    for (int i=0; i<N; i++){
                        cout << arrSorted[i] << ' ';
                    }
                cout << "\n\n";
                cout << "Пузырьковая сортировка выполнялась " << duration_cast<nanoseconds>(end - start).count() << " наносекунд\n\n";
                break;
            }
            case 2:{
                start = steady_clock::now();
                shakerSort(arr, arrSorted, N);
                end = steady_clock::now();
                cout << "Отсортированный массив:\n";
                    for (int i=0; i<N; i++){
                        cout << arrSorted[i] << ' ';
                    }
                cout << "\n\n";
                cout << "Шейкерная сортировка выполнялась " << duration_cast<nanoseconds>(end - start).count() << " наносекунд\n\n";
                break;
            }
            case 3:{
                start = steady_clock::now();
                selectionSort(arr, arrSorted, N);
                end = steady_clock::now();
                cout << "Отсортированный массив:\n";
                    for (int i=0; i<N; i++){
                        cout << arrSorted[i] << ' ';
                    }
                cout << "\n\n";
                cout << "Сортировка выбором выполнялась " << duration_cast<nanoseconds>(end - start).count() << " наносекунд\n\n";
                break;
            }
            case 4:{
                start = steady_clock::now();
                gnomeSort(arr, arrSorted, N);
                end = steady_clock::now();
                cout << "Отсортированный массив:\n";
                    for (int i=0; i<N; i++){
                        cout << arrSorted[i] << ' ';
                    }
                cout << "\n\n";
                cout << "Гномья сортировка выполнялась " << duration_cast<nanoseconds>(end - start).count() << " наносекунд\n\n";
                break;
            }
            case 5:{
                start = steady_clock::now();
                quickSort(arr, arrSorted, 0, N-1);
                end = steady_clock::now();
                cout << "Отсортированный массив:\n";
                    for (int i=0; i<N; i++){
                        cout << arrSorted[i] << ' ';
                    }
                cout << "\n\n";
                cout << "Быстрая сортировка (квиксорт) выполнялась " << duration_cast<nanoseconds>(end - start).count() <<
                    " наносекунд\n\n";
                break;
            }

            case 6:{
                start = steady_clock::now();
                int minEl = arr[0], maxEl = arr[0];
                for(int i=0; i<N; i++){
                    if(arr[i]<minEl)
                        minEl = arr[i];
                    if(arr[i]>maxEl)
                        maxEl = arr[i];
                }
                end = steady_clock::now();
                cout << "В неотсортированном массиве минимальный элемент " << minEl << " и максимальный элемент " << maxEl << " были найдены за " <<
                    duration_cast<nanoseconds>(end - start).count() << " наносекунд\n";

                start = steady_clock::now();
                minEl = arrSorted[0], maxEl = arrSorted[N-1];
                int average;
                end = steady_clock::now();
                cout << "В отсортированном массиве минимальный элемент " << minEl << " и максимальный элемент " << maxEl << " были найдены за " <<
                    duration_cast<nanoseconds>(end - start).count() << " наносекунд\n";
                average = static_cast<int>((minEl+maxEl)/2);
                cout << "Cреднее значение максимального и минимального элементов: " << average << "\n\n";

                //неотсортированный
                int count;
                start = steady_clock::now();
                int *arrOfIndexes = unsortedArrayBinarySearch(arr, average, N, count);
                end = steady_clock::now();
                if (count!=0){
                    cout << "В неотсортированном массиве найдено " << count << " совпадающих элементов\n";
                    cout << "Их индексы:\n";
                    for(int i=0; i<count ; i++)
                        cout << arrOfIndexes[i] << " ";
                    cout << "\n\n";
                }
                else
                    cout << "Совпадающие элементы не найдены\n\n";
                cout << "В неотсортированном массиве время затраченное на поиски совпадающих элементов "<<
                    duration_cast<nanoseconds>(end - start).count() << " наносекунд\n\n";

                 //отсортированный
                start = steady_clock::now();
                auto rezult = sortedArrayBinarySearch(arrSorted, average, 0, N-1);
                end = steady_clock::now();
                if (rezult.first != -1){
                    cout << "В отсортированном массиве найдено " << rezult.second - rezult.first + 1 << " совпадающих элементов\n";
                    cout << "Их индексы:\n";
                    for(int i=rezult.first; i<=rezult.second; i++)
                        cout << i << " ";
                    cout << "\n\n";
                }
                else
                    cout << "Совпадающие элементы не найдены\n\n";
                cout << "В отсортированном массиве время затраченное на поиски совпадающих элементов "<<
                    duration_cast<nanoseconds>(end - start).count() << " наносекунд\n\n";
                break;
            }
            case 7:{
                int value;
                cout << "Выберите число:\n";
                cin >> value;
                cout << numberAreSmaller(arrSorted, value, N) << "\n\n";
                break;
            }
            case 8:{
                int value;
                cout << "Выберите число:\n";
                cin >> value;
                cout << numberAreBigger(arrSorted, value, N) << "\n\n";
                break;
            }
            case 9:{
                int value;
                cout << "Выберите число:\n";
                cin >> value;
                if(binarySearch(arrSorted, value, 0, N-1))
                    cout << "Число содержится в массиве\n\n";
                else
                    cout << "Число не содержится в массиве\n\n";
                break;
            }
            case 10:{
                int index1, index2;
                cout << "Введите 2 индекса:\n";
                cin >> index1 >> index2;
                swap(arrSorted[index1], arrSorted[index2]);
                for(int i=0; i<N; i++){
                    cout << arrSorted[i] << " ";
                }
                cout << "\n\n";
                break;
            }
            default:
                cout << "Введено неверное значение\n";
        }
        cout << "Выберите операцию:\n"
                "0 - конец\n"
                "1 - отсортировать массив, используя пузырьковую сортировку\n"
                "2 - отсортировать массив, используя шейкерную сортировку\n"
                "3 - отсортировать массив, используя сортировку выбором\n"
                "4 - отсортировать массив, используя гномью сортировку\n"
                "5 - отсортировать массив, используя быструю сортировку (квиксорт)\n"
                "6 - найти минимальный и максимальный элемент массива\n"
                "7 - вывести количество элементов в отсортированном массиве, меньших выбранного числа\n"
                "8 - вывести количество элементов в отсортированном массиве, больших выбранного числа\n"
                "9 - узнать, есть ли выбранное число в отсортированном массиве\n"
                "10 - поменять местами элементы в отсортированном массиве по индексам\n\n";
        cin >> choice;
    }
    while(choice);
    return 0;
}

