#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <functional>
/*
curl -b "session=53616c7465645f5fc94a7fdb39ae9725dc3b37ba54d57d5c5f8be11c6cc990066f96fcb632b8c11f63cfd01145a3cee1925f103fe8dc4bb49cc98feb2a87b7a2" \
  -o DustyShed_input.txt \
  https://adventofcode.com/2026/day/1/input

*/

int main() {
    std::ifstream f("DustyShed_input.txt");

    if (!f) {
        std::cerr << "Error: input file not found" << std::endl;
        return -1;
    }
    std::string line{};
    std::unordered_map<int, int> counter{};
    
    while (getline(f,line)){
        int val = stoi(line);
        if (auto it = counter.find(val); it != counter.end()) {
            it->second++;
        } else counter[val] = 1;
    }
    using obj = std::pair<int, int>;
    auto max_cmp = [](const obj& a,const obj& b) { return a.second < b.second;};
    auto min_cmp = [](const obj& a,const obj& b) { return a.second > b.second;};
    std::priority_queue<obj, std::vector<obj>, decltype(max_cmp)> max_pq(counter.begin(), counter.end());
    std::priority_queue<obj, std::vector<obj>, decltype(min_cmp)> min_pq(counter.begin(), counter.end());

    long long res = 1;
    res *= max_pq.top().first; max_pq.pop();
    res *= max_pq.top().first; max_pq.pop();
    res *= max_pq.top().first;
    std::cout << "Part 1: " << res << std::endl;

    res = 1;
    res *= min_pq.top().first; min_pq.pop();
    res *= min_pq.top().first; min_pq.pop();
    res *= min_pq.top().first;
    std::cout << "Part 2: " << res << std::endl;

    f.close();
    return 0;
}