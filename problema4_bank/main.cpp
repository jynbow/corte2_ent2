#include <iostream>
#include <mutex>
#include <optional>
#include <thread>
#include <vector>

class BankAccount {
private:
    std::optional<int> balance;
    mutable std::mutex mtx;

public:
    BankAccount() : balance(std::nullopt) {}

    void open() {
        std::lock_guard<std::mutex> lock(mtx);
        balance = 0;
    }

    void close() {
        std::lock_guard<std::mutex> lock(mtx);
        balance = std::nullopt;
    }

    std::optional<int> get_balance() const {
        std::lock_guard<std::mutex> lock(mtx);
        return balance;
    }

    std::optional<int> deposit(int amount) {
        std::lock_guard<std::mutex> lock(mtx);
        if (!balance.has_value() || amount <= 0) return std::nullopt;
        *balance += amount;
        return balance;
    }

    std::optional<int> withdraw(int amount) {
        std::lock_guard<std::mutex> lock(mtx);
        if (!balance.has_value() || amount <= 0) return std::nullopt;
        if (amount > *balance) return std::nullopt;
        *balance -= amount;
        return balance;
    }
};

int main() {
    // ── Test básico ──────────────────────────────────────────────────────
    BankAccount account;
    account.open();
    std::cout << "Balance inicial: " << *account.get_balance() << "\n"; // 0

    account.deposit(100);
    account.deposit(50);
    account.withdraw(30);
    std::cout << "Balance tras ops: " << *account.get_balance() << "\n"; // 120

    // ── Test threading: 100 hilos (50 deposits +10, 50 withdraws -5) ─────
    // Resultado esperado: 120 + (50*10) - (50*5) = 370
    std::vector<std::thread> threads;
    for (int i = 0; i < 50; i++) {
        threads.emplace_back([&account]() { account.deposit(10);  });
        threads.emplace_back([&account]() { account.withdraw(5);  });
    }
    for (auto& t : threads) t.join();

    int final_balance = *account.get_balance();
    std::cout << "Balance stress test: " << final_balance << "\n";
    std::cout << (final_balance == 370 ? "CORRECTO" : "FALLO") << "\n";

    // ── Test cuenta cerrada ──────────────────────────────────────────────
    account.close();
    auto result = account.deposit(50);
    std::cout << "Deposit cuenta cerrada: "
              << (result.has_value() ? "OK" : "FAIL (esperado)") << "\n";

    return 0;
}