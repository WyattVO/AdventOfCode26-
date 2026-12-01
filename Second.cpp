#include <iostream>
#include <vector>

int main()
{
    std::vector<long long> ids;    // unique IDs seen
    std::vector<int> counts;       // counts[i] = how many times ids[i] appeared

    // get input with cin (reads until end of input)
    long long x;
    while (std::cin >> x) {
        bool found = false;
        for (size_t i = 0; i < ids.size(); ++i) {   // O(n) search
            if (ids[i] == x) {
                counts[i]++;                        // add to the count at that same index
                found = true;
                break;
            }
        }
        if (!found) {
            ids.push_back(x);
            counts.push_back(1);
        }
    }

    if (ids.size() < 3) {
        std::cout << "Need at least 3 distinct IDs\n";
        return 1;
    }

    // find the 3 highest counts: pick the max, mark it used, repeat 3 times
    std::vector<bool> used(ids.size(), false);
    long long product = 1;
    for (int k = 0; k < 3; ++k) {
        int best = -1;
        int bestCount = 10000000;   // a count, not an index
        for (size_t i = 0; i < ids.size(); ++i) {
            if (!used[i] && counts[i] < bestCount) {
                best = static_cast<int>(i);
                bestCount = counts[i];
            }
        }
        used[best] = true;
        std::cout << ids[best] << " (" << counts[best] << " times)\n";  // same index gives the ID back
        product *= ids[best];
    }

    std::cout << product << "\n";
    return 0;
}