#include <iostream>
#include <vector>
#include <algorithm>

class ExamTracker {
private:
    std::vector<int>       times;
    std::vector<long long> prefix;

public:
    ExamTracker() {}

    void record(int time, int score) {
        times.push_back(time);
        long long prev = prefix.empty() ? 0 : prefix.back();
        prefix.push_back(prev + score);
    }

    long long totalScore(int startTime, int endTime) {
        auto lo = std::lower_bound(times.begin(), times.end(), startTime);
        auto hi = std::upper_bound(times.begin(), times.end(), endTime);

        int l = lo - times.begin();
        int r = hi - times.begin();

        if (l >= r) return 0;

        long long right_sum = prefix[r - 1];
        long long left_sum  = (l > 0) ? prefix[l - 1] : 0;
        return right_sum - left_sum;
    }
};

int main() {
    ExamTracker et;

    et.record(1, 98);
    std::cout << et.totalScore(1, 1) << "\n"; // 98  ✓

    et.record(5, 99);
    std::cout << et.totalScore(1, 3) << "\n"; // 98  ✓
    std::cout << et.totalScore(1, 5) << "\n"; // 197 ✓
    std::cout << et.totalScore(3, 4) << "\n"; // 0   ✓
    std::cout << et.totalScore(2, 5) << "\n"; // 99  ✓

    return 0;
}