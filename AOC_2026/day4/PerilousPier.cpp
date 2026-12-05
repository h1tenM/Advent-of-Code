#include <iostream>
#include <vector>
#include <fstream>
#include <assert.h>
#include <optional>


// b is barcode substr
bool fit_a_to_b(std::string& a, const std::string& b) {
    // assert(a.size() <= b.size());
    for(int i = 0; i < b.size(); ++i) {
        std::cout << "fit a to b: " << a << " " << b << std::endl;
        if (b[i] == '?') continue;
        if (a[i] == '?') {
            a[i] = b[i];
            continue;
        }
        if (a[i] != b[i]) {
            std::cout << "fit fail"<< std::endl;
            return false;
        }
    }
    return true;
}

bool match_length_n(std::string barcode, int n) {
    assert(n <= barcode.size());
    std::string l = barcode.substr(0,n);

    for(int i{n}; i < barcode.size(); i += n) {
        if (!fit_a_to_b(l, barcode.substr(i, n))) return false;
    }
    int p = barcode.size() % n;

    std::cout << "tail of barcode: " << barcode.substr(barcode.size() - p, barcode.size()) << std::endl;

    if (!fit_a_to_b(l, barcode.substr(barcode.size() - p, barcode.size()))) return false;
    return true;
}

int main() {
    std::ifstream f("PerilousPier_input.txt");

    if (!f) {
        std::cerr << "Error: input file not found" << std::endl;
        return -1;
    }
    std::string line;
    std::vector<std::string> input{};
    std::string input_2{}; // for part2

    while(getline(f,line)) {
        input.emplace_back(line);
        input_2 += line;
    }
    input.emplace_back(input_2);

    
    size_t result{};
    for(size_t i{}; i < input.size(); ++i) {
        if (i == input.size() - 1) {
            std::cout << "part2: " << std::endl;
        }
        std::cout << input[i] << std::endl;
        for(size_t n{1}; n <= input[i].size(); ++n) {
            std::cout << "len: " << n << std::endl;
            if (match_length_n(input[i], n)) {
                result += n;
                std::cout << "Wroks with : " << n << std::endl << std::endl;
                break;
            }
        }
    }

    std::cout << "Part1: " << result << std::endl; // part2 + part1

}

