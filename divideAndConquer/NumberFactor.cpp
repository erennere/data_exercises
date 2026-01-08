#include <vector>
#include <iostream>
#include <charconv>
#include <string>
#include <stdexcept>

std::vector<std::vector<int>> findPermutations(int n, const std::vector<int>& constituencies){
    std::vector<std::vector<int>> temp;
    for (const auto& i: constituencies){
        if (i > n) continue;
        if (n > i) {
            auto part = findPermutations(n - i, constituencies);
            for (auto& perm : part) {
                perm.push_back(i);
                temp.push_back(perm);
            }
        }
        else {
            temp.push_back({i});
        }
    }
    return temp;
}

int to_int(const std::string& s) {
    int v;
    auto [p, ec] = std::from_chars(s.data(), s.data() + s.size(), v);
    if (ec != std::errc()) throw std::runtime_error("invalid int");
    return v;
}

int main(){
    int n;
    std::vector<int> numbers;
    std::string text;

    std::cout << "please enter the number which should be splitted into its constituencies: ";
    std::cin >> n;

    std::cout << "please enter the numbers used in factoring separated by a comma, i.e. 1,2,3: ";
    std::cin >> text;

    while (true) {
        size_t index = text.find(',');
        if (index == std::string::npos) {
            numbers.push_back(to_int(text));
            break;
        }
        numbers.push_back(to_int(text.substr(0, index)));
        text = text.substr(index + 1);
    }

    auto perms = findPermutations(n, numbers);
    for (const auto& k : perms) {
        std::cout << "{";
        for (auto it = k.begin(); it != k.end(); ++it)
            std::cout << *it << (it == k.end() - 1 ? "}" : ", ");
        std::cout << std::endl;
    }
    return 0;
}