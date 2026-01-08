#include <string>
#include <vector>
#include <iostream>
#include <algorithm>

struct House{
    std::string name;
    int value;
    House(std::string name, int value):name(name), value(value){}
};

std::pair<int, std::vector<int>> houseThief(const std::vector<House>& houses, int index=0){
    if (houses.empty() || index >= houses.size()) return {0, {}};
    if (houses.size() - index == 1) return {houses[index].value, {index}};

    int value1 {houses[index].value};
    std::vector<int> indices1;
    if (houses.size() - index > 2){
        auto [temp_val, temp] = houseThief(houses, index+2);
        value1 += temp_val;
        indices1 = temp;
    }
    indices1.push_back(index);

    auto [value2, indices2] = houseThief(houses, index+1);
    if (value1 >= value2) return {value1, indices1};
    else return {value2, indices2};
}

int main(){
    House h1 = House("1", 23);
    House h2 = House("2", 9);
    House h3 = House("3", 5);
    House h4 = House("4", 14);
    House h5 = House("5", 8);
    House h6 = House("6", 53);
    House h7 = House("7", 11);
    std::vector<House> houses{h1, h2, h3, h4, h5, h6, h7};

    auto [value, indices] = houseThief(houses);
    std::sort(indices.begin(), indices.end());
    
    std::cout << "Total stolen amount: " << value << std::endl;
    for (int index : indices) {
        std::cout << "House: " << houses[index].name << ", stolen amount: " << houses[index].value << std::endl; }
    return 0;
} 