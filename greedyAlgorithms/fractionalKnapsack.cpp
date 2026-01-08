#include <vector>
#include <algorithm>
#include <string>
#include <iostream>
struct Matter {
    std::string name;
    int weight;
    int value;
    double value_density;
    Matter(std::string name, int weight, int value): name(name), weight(weight), value(value), value_density(static_cast<double>(value)/weight){}  
    };

void solveKnapsack(const std::vector<Matter>& stuff, double capacity){
    std::vector<Matter> matters = stuff;
    std::sort(matters.begin(), matters.end(), [](const Matter& m1, const Matter& m2){return m1.value_density > m2.value_density;});

    double remaining {capacity};
    double total_value {0.0};
    for (const Matter& matter : matters){
        if (remaining <= 0.0) break;
        if (matter.weight <= remaining) {
            total_value += matter.value;
            remaining -= matter.weight;
            std::cout << matter.name << ": " << matter.weight << ", value: " << matter.value << std::endl;
        } else{
            total_value += matter.value_density * remaining;
            remaining = 0,0;
            std::cout << matter.name << ": " << matter.weight << ", value: " << matter.value_density * remaining << std::endl;
        }
    }
    std::cout << "total value: " << total_value << std::endl;
}
int main(){
    std::vector<Matter> items = {
        {"A", 10, 30},
        {"B", 20, 100},
        {"C", 30, 120}
    };
    double capacity {75};
    solveKnapsack(items, capacity);
    return 0;
}
