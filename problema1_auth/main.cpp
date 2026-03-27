#include <iostream>
#include <string>
#include <unordered_map>

class AuthenticationManager {
private:
    int ttl;
    std::unordered_map<std::string, int> tokens;

public:
    AuthenticationManager(int timeToLive) {
        ttl = timeToLive;
    }

    void generate(std::string tokenId, int currentTime) {
        tokens[tokenId] = currentTime + ttl;
    }

    void renew(std::string tokenId, int currentTime) {
        if (tokens.count(tokenId) && tokens[tokenId] > currentTime)
            tokens[tokenId] = currentTime + ttl;
    }

    int countUnexpiredTokens(int currentTime) {
        int count = 0;
        for (auto& [id, expiry] : tokens)
            if (expiry > currentTime) count++;
        return count;
    }
};

int main() {
    AuthenticationManager am(5);

    am.renew("aaa", 1);             // ignorado, no existe
    am.generate("aaa", 2);          // expira en 7
    std::cout << am.countUnexpiredTokens(6) << "\n"; // 1 ✓

    am.generate("bbb", 7);          // expira en 12
    am.renew("aaa", 8);             // ignorado, expiró en 7
    am.renew("bbb", 10);            // renovado, expira en 15
    std::cout << am.countUnexpiredTokens(15) << "\n"; // 0 ✓

    return 0;
}