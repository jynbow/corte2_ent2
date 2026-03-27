#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cctype>

namespace square_code {

    std::string encode(const std::string& plaintext) {
        std::string normalized;
        for (char ch : plaintext)
            if (std::isalpha(ch) || std::isdigit(ch))
                normalized += std::tolower(ch);

        int n = normalized.size();
        if (n == 0) return "";

        int c = static_cast<int>(std::ceil(std::sqrt(static_cast<double>(n))));
        int r = static_cast<int>(std::ceil(static_cast<double>(n) / c));

        std::string padded = normalized + std::string(r * c - n, ' ');

        std::vector<std::string> chunks(c);
        for (int j = 0; j < c; j++)
            for (int i = 0; i < r; i++)
                chunks[j] += padded[i * c + j];

        std::string result;
        for (int j = 0; j < c; j++) {
            if (j > 0) result += ' ';
            result += chunks[j];
        }
        return result;
    }

} // namespace square_code

int main() {
    // Test 1: ejemplo del enunciado
    std::string r1 = square_code::encode(
        "If man was meant to stay on the ground, god would have given us roots."
    );
    std::cout << r1 << "\n";
    // Esperado: "imtgdvs fearwer mayoogo anouuio ntnnlvt wttddes aohghn  sseoau "

    // Test 2: string vacío
    std::cout << "[" << square_code::encode("") << "]\n"; // []

    // Test 3: una sola palabra
    std::cout << square_code::encode("Hello") << "\n"; // "ho el ll"

    return 0;
}