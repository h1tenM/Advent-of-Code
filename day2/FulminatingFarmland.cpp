#include <iostream>
#include <unordered_map>
#include <fstream>

// relative to r, excluding r 
std::unordered_map<char, uint> waypoints{
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};



int main() {
    std::ifstream f("FulminatingFarmland_input.txt");
    if (!f) {
        std::cerr << "Error: input file not found" << std::endl;
        return -1;
    }
    std::string line, program;
    while(getline(f,line)) {
        program += line;
    }

    char curr_pos = 'r';
    int dist{};
    for (auto c : program) {
        std::cout << dist << " || " << curr_pos << std::endl;
        if (c == curr_pos) {
            dist += 6;
        }
        else if (waypoints[c] > waypoints[curr_pos]) {
            dist += waypoints[c] - waypoints[curr_pos];
            curr_pos = c;
        }
        else if (waypoints[c] < waypoints[curr_pos]) {
            dist += (6 - waypoints[curr_pos]) + waypoints[c];
            curr_pos = c;
        }
    }
    std::cout << "Part2: "<< dist << " || " << curr_pos << std::endl;


    // Task II:
    int keys_freq[6] = {0,0,0,0,0,0};
    for (char c : program) {
        switch (c) {
            case 'r':
                keys_freq[0] += 1;
                break;
            case 'v':
                keys_freq[1] += 1;
                break;
            case 'b':
                keys_freq[2] += 1;
                break;
            case 'g':
                keys_freq[3] += 1;
                break;
            case 'y':
                keys_freq[4] += 1;
                break;
            case 'o':
                keys_freq[5] += 1;
                break;
            default:
                // Ignore any other characters
                break;
        }
    }
    
    const char chars[6] = {'r', 'v', 'b', 'g', 'y', 'o'};
    
    std::string encoded = "";
    
    for (size_t i = 0; i < 6; ++i) {
        encoded += chars[i];
        encoded += std::to_string(keys_freq[i]);
    }
    std::cout << "encoded: " << encoded << '\n';
    
    // vrvbvg -> r1v3b1g1y0o0 -> 6 +5 +2x6 +5 +5
    // groovyyoyo -> r1v1b0g1y3o4 -> 6 +5 +4 +5 +2x6 +5 +3x6
    
    long long total = 0;
    int skipped = 0;
    bool found_first = false;
    
    for (size_t i = 0; i < 6; ++i) {
        int count = keys_freq[i];
    
        if (count == 0) {
            if (found_first) {
                skipped++;
            }
            continue;
        }
    
        if (!found_first) {
            // First non-zero key contributes 6 * count
            total += 6 * count;
            found_first = true;
        } else {
            // Subsequent keys contribute (5 - skipped) + 6 * (count - 1)
            total += (5 - skipped) + 6 * (count - 1);
        }
    
        skipped = 0;
    }
    
    std::cout << "Part2: " << total << '\n';
    return 0;
    
}