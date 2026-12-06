#include <iostream>
#include <vector>
using namespace std;

// Counting sort for non-negative integers.
void countingSort(vector<int>& a) {
    if (a.empty()) return;
    int maximum = *max_element(a.begin(), a.end());
    if (maximum < 0) throw invalid_argument("Only non-negative values supported");
    vector<int> count(maximum + 1, 0);
    for (int x : a) ++count[x];
    int k = 0;
    for (int value = 0; value <= maximum; ++value)
        while (count[value]--) a[k++] = value;
}

void shellSort(vector<int>& a) {
    for (int gap = (int)a.size() / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < (int)a.size(); ++i) {
            int temp = a[i], j = i;
            while (j >= gap && a[j - gap] > temp) {
                a[j] = a[j - gap]; j -= gap;
            }
            a[j] = temp;
        }
    }
}

int main() {
    vector<int> a = {8, 3, 7, 4, 2, 2, 9};
    countingSort(a);
    cout << "Counting sort: ";
    for (int x : a) cout << x << ' ';
    cout << '\n';

    vector<int> b = {19, 2, 31, 45, 6, 11, 121, 27};
    shellSort(b);
    cout << "Shell sort: ";
    for (int x : b) cout << x << ' ';
    cout << '\n';
}
