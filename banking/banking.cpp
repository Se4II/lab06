#include "banking.h"
#include <algorithm>

namespace banking {

// Transaction
Transaction::Transaction(const std::string& from, const std::string& to, double amount)
    : from_(from), to_(to), amount_(amount) {}

std::string Transaction::getFrom() const { return from_; }
std::string Transaction::getTo() const { return to_; }
double Transaction::getAmount() const { return amount_; }
bool Transaction::isValid() const { return amount_ > 0.0 && !from_.empty() && !to_.empty(); }

// Account
Account::Account(const std::string& id, double balance)
    : id_(id), balance_(balance) {}

std::string Account::getId() const { return id_; }
double Account::getBalance() const { return balance_; }

bool Account::deposit(double amount) {
    if (amount <= 0.0) return false;
    balance_ += amount;
    transactions_.emplace_back("SYSTEM", id_, amount);
    return true;
}

bool Account::withdraw(double amount) {
    if (amount <= 0.0 || amount > balance_) return false;
    balance_ -= amount;
    transactions_.emplace_back(id_, "SYSTEM", amount);
    return true;
}

bool Account::transferTo(Account& target, double amount) {
    if (!withdraw(amount)) return false;
    if (!target.deposit(amount)) {
        deposit(amount); // rollback
        return false;
    }
    transactions_.emplace_back(id_, target.getId(), amount);
    return true;
}

void Account::addTransaction(const Transaction& tx) {
    transactions_.push_back(tx);
}

size_t Account::getTransactionCount() const {
    return transactions_.size();
}

} // namespace banking
