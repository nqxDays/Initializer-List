#include <iostream>
#include <initializer_list>

using namespace std;

template <typename T>
class Array {
private:
    T* data;
    int size;

public:
    Array() : data(nullptr), size(0) {}

    Array(int s) : size(s) {
        data = new T[size];
    }

    Array(initializer_list<T> list) {
        size = list.size();
        data = new T[size];
        int i = 0;
        for (auto& el : list) {
            data[i++] = el;
        }
    }

    Array(const Array& other) {
        size = other.size;
        data = new T[size];
        for (int i = 0; i < size; i++)
            data[i] = other.data[i];
    }

    ~Array() {
        delete[] data;
    }

    int getSize() const {
        return size;
    }

    T& operator[](int index) {
        return data[index];
    }

    const T& operator[](int index) const {
        return data[index];
    }

    void print() const {
        for (int i = 0; i < size; i++)
            cout << data[i] << " ";
        cout << endl;
    }
};

template <typename T>
T findMax(const Array<T>& arr) {
    T max = arr[0];
    for (int i = 1; i < arr.getSize(); i++)
        if (arr[i] > max)
            max = arr[i];
    return max;
}

template <typename T>
T findMin(const Array<T>& arr) {
    T min = arr[0];
    for (int i = 1; i < arr.getSize(); i++)
        if (arr[i] < min)
            min = arr[i];
    return min;
}

template <typename T>
void sortArray(Array<T>& arr) {
    for (int i = 0; i < arr.getSize() - 1; i++) {
        for (int j = 0; j < arr.getSize() - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                T temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

template <typename T>
int binarySearch(const Array<T>& arr, T value) {
    int left = 0;
    int right = arr.getSize() - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == value)
            return mid;
        else if (arr[mid] < value)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

template <typename T>
void replace(Array<T>& arr, T oldValue, T newValue) {
    for (int i = 0; i < arr.getSize(); i++)
        if (arr[i] == oldValue)
            arr[i] = newValue;
}

int main() {
    Array<int> arr = { 5, 2, 8, 1, 4 };

    cout << "Original: ";
    arr.print();

    cout << "Max: " << findMax(arr) << endl;
    cout << "Min: " << findMin(arr) << endl;

    sortArray(arr);
    cout << "Sorted: ";
    arr.print();

    cout << "Index of 4: " << binarySearch(arr, 4) << endl;

    replace(arr, 4, 100);
    cout << "After replace: ";
    arr.print();

    return 0;
}