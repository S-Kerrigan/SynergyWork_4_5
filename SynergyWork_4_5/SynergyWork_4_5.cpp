#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// задача с leetcode однако

long long maxResultOfSubsequence(vector<int>& nums, int k) {
    int n = nums.size();
    if (n < k) return 0;
        
    sort(nums.begin(), nums.end());                                 // сортировка массива для удобства работы с отрицательными числами
            
    vector<vector<long long>> dp(                                   // таблица: dp[i][j] - максимальное произведение j элементов из первых i
        n + 1, 
        vector<long long>(k + 1, 0)
    );
        
                                                                    // произведение нуля элементов равно 1, потому что это нейтральный элемент для операции умножения, поэтому...
    for (int i = 0; i <= n; i++) {                                  // базовый случай: произведение 0 элементов равно 1
        dp[i][0] = 1;
    }
    
    for (int i = 1; i <= n; i++) {                                              // заполнение таблицы
        for (int j = 1; j <= min(i, k); j++) {            
            long long element = dp[i - 1][j];                                   // не берем текущий элемент            
            long long currentElement = dp[i - 1][j - 1] * nums[i - 1];          // берем текущий элемент
            
            dp[i][j] = max(element, currentElement);                            // поиск и выбор максимального значения
        }
    }

    return dp[n][k];
}

int main() {
    vector<int> nums1 = { 1, 2, 3, 10 };
    int k1 = 3;
    cout << "Maxiaml result for subsequance k=" << k1 << ": " << maxResultOfSubsequence(nums1, k1) << endl;

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
