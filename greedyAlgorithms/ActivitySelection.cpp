#include <unordered_map>
#include <vector>
#include <algorithm>
#include <iostream>

template<typename T>
void merge(std::vector<T>& arr, int left, int right) {
    if (right - left <= 1) return;

    int mid = (left + right) / 2;
    merge(arr, left, mid);
    merge(arr, mid, right);

    std::vector<T> merged;
    merged.reserve(right - left);

    int l = left;
    int r = mid;

    while (l < mid && r < right) {
        if (arr[l] < arr[r])
            merged.push_back(arr[l++]);
        else
            merged.push_back(arr[r++]);
    }

    std::for_each(arr.begin() + l, arr.begin() + mid, [&](const T& x) {merged.push_back(x);});
    std::for_each(arr.begin() + r, arr.begin() + right, [&](const T& x) {merged.push_back(x);});
    std::copy(merged.begin(), merged.end(), arr.begin() + left);
}

template<typename T>
void mergeSort(std::vector<T>& arr) {
    merge(arr, 0, arr.size());
}

void printMaxActivities(const std::unordered_map<char, std::vector<int>>& activities){
    std::unordered_map<int, std::vector<std::pair<int, char>>> dict;
    std::vector<int> finish_values;
    for (const auto& [key, range] : activities) {
        finish_values.push_back(range[1]);
        dict[range[1]].emplace_back(range[0], key);
    }
    mergeSort(finish_values);

    int finish {0};
    for (auto& finish_time : finish_values){
        const auto& arr = dict[finish_time];
        for (const auto& [start_time, key] : arr){
            if (finish <= start_time){
                std::cout << "project: " << key << ", start: " << start_time << ", finish: " << finish_time << std::endl;
                finish = finish_time;
            }
        }
    }
}

int main(){
    std::unordered_map<char, std::vector<int>> activities{
        {'A', {0, 6}},
        {'B', {3, 4}},
        {'C', {1, 2}},
        {'D', {5, 8}},
        {'E', {5, 7}},
        {'F', {8, 9}}
    };
    printMaxActivities(activities);
    return 0;
}