#include <iostream>
#include <vector>
using namespace std;

void print(const vector<int>& a) {
    for (int x : a) cout << x << ' ';
    cout << '\n';
}

void bubbleSort(vector<int>& a) {
    for (int i = 0; i < (int)a.size() - 1; ++i)
        for (int j = 0; j < (int)a.size() - i - 1; ++j)
            if (a[j] > a[j + 1]) swap(a[j], a[j + 1]);
}

void selectionSort(vector<int>& a) {
    for (int i = 0; i < (int)a.size(); ++i) {
        int mn = i;
        for (int j = i + 1; j < (int)a.size(); ++j)
            if (a[j] < a[mn]) mn = j;
        swap(a[i], a[mn]);
    }
}

void insertionSort(vector<int>& a) {
    for (int i = 1; i < (int)a.size(); ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}

void merge(vector<int>& a, int l, int m, int r) {
    vector<int> left(a.begin() + l, a.begin() + m + 1);
    vector<int> right(a.begin() + m + 1, a.begin() + r + 1);
    int i = 0, j = 0, k = l;
    while (i < (int)left.size() && j < (int)right.size())
        a[k++] = (left[i] <= right[j]) ? left[i++] : right[j++];
    while (i < (int)left.size()) a[k++] = left[i++];
    while (j < (int)right.size()) a[k++] = right[j++];
}

void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    merge(a, l, m, r);
}

int partitionArray(vector<int>& a, int low, int high) {
    int pivot = a[high], i = low - 1;
    for (int j = low; j < high; ++j)
        if (a[j] <= pivot) swap(a[++i], a[j]);
    swap(a[i + 1], a[high]);
    return i + 1;
}

void quickSort(vector<int>& a, int low, int high) {
    if (low >= high) return;
    int p = partitionArray(a, low, high);
    quickSort(a, low, p - 1);
    quickSort(a, p + 1, high);
}

void heapify(vector<int>& a, int n, int i) {
    int largest = i, left = 2 * i + 1, right = 2 * i + 2;
    if (left < n && a[left] > a[largest]) largest = left;
    if (right < n && a[right] > a[largest]) largest = right;
    if (largest != i) { swap(a[i], a[largest]); heapify(a, n, largest); }
}

void heapSort(vector<int>& a) {
    int n = (int)a.size();
    for (int i = n / 2 - 1; i >= 0; --i) heapify(a, n, i);
    for (int i = n - 1; i > 0; --i) {
        swap(a[0], a[i]);
        heapify(a, i, 0);
    }
}

int main() {
    vector<int> original = {64, 25, 12, 22, 11};
    vector<int> a = original;

    a = original; bubbleSort(a);   cout << "Bubble:    "; print(a);
    a = original; selectionSort(a);cout << "Selection: "; print(a);
    a = original; insertionSort(a);cout << "Insertion: "; print(a);
    a = original; mergeSort(a, 0, (int)a.size() - 1); cout << "Merge:     "; print(a);
    a = original; quickSort(a, 0, (int)a.size() - 1); cout << "Quick:     "; print(a);
    a = original; heapSort(a);     cout << "Heap:      "; print(a);
}
