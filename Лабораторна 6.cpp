#include <iostream>
#include <vector>

using namespace std;

bool findSubset(int index, int currentSum, int K, const vector<int>& arr, vector<int>& subset) {
    if (currentSum == K && !subset.empty()) {
        return true;
    }

    if (index == arr.size()) {
        return false;
    }

    subset.push_back(arr[index]);
    if (findSubset(index + 1, currentSum + arr[index], K, arr, subset)) {
        return true;
    }

    subset.pop_back();
    
    return findSubset(index + 1, currentSum, K, arr, subset);
}

int main() {
    int n, K;
    cout << "Enter the number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter the array elements: ";
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    cout << "Enter the target sum K: ";
    cin >> K;

    vector<int> subset;

    if (findSubset(0, 0, K, arr, subset)) {
        cout << "Found subset: ";
        for (int x : subset) {
            cout << x << " ";
        }
        cout << endl;
    } else {
        cout << "No subset with sum " << K << " exists." << endl;
    }

    return 0;
}

