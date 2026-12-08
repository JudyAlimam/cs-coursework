#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> subsetSumAll(const vector<int>& arr, int target) {
    int n = arr.size();
    int totalSubsets = 1 << n; // There are 2^n subsets in total
    vector<vector<int>> allSubsets; // store all matching subsets


    for (int mask = 0; mask < totalSubsets; mask++) {
        int sum = 0;                // To keep track of the current subset sum
        vector<int> subset;         // To store the numbers in the current subset
        
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {   
                sum += arr[i];       // Add it to the sum
                subset.push_back(arr[i]); // And also store it
            }
        }

        if (sum == target) {
            allSubsets.push_back(subset); // save subset if it matches target
        }
    }

    return allSubsets; // return all subsets that work
}

int main() {
    int n, target;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter the elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
  
    cout << "Enter the target sum: ";
    cin >> target;

    // Find all subsets that sum to target
    vector<vector<int>> results = subsetSumAll(arr, target);

    if (!results.empty()) {
        cout << "Subsets found:\n";
        for (auto &subset : results) {
            for (int num : subset) cout << num << " ";
            cout << endl;
        }
    } else {
        cout << "No subset matches the target sum." << endl;
    }

    return 0;
}
