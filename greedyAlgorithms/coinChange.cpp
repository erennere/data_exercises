#include <vector>
#include <algorithm>
#include <iostream>
void coinChange(const std::vector<int>& coins, double amount){
    std::vector<int> temp = coins;
    std::sort(temp.begin(), temp.end());
    while (amount != 0.0) {
        int x = temp.back();
        temp.pop_back();
        double new_amount = amount - static_cast<double>(x);

        if (new_amount >= 0.0){
            amount = new_amount;
            std::cout << x << std::endl;
        }
    }
}
int main(){
    std::vector<int> coins {1, 1, 1, 1, 1, 1, 1, 2, 5, 5, 5, 5, 10, 10, 10, 10, 10, 50, 50, 50, 50, 100, 100, 200, 200, 1000, 1000};
    coinChange(coins, 247.0);
    return 0;
}