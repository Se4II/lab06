#pragma once
#include <string>
#include <vector>
#include <memory>

namespace banking {

class Transaction {
public:
    Transaction(const std::string& from, const std::string& to, double amount);
    std::string getFrom() const;
    std::string getTo() const;
    double getAmount() const;
    bool isValid() const;
private:
    std::string from_, to_;
    double amount_;
};

class Account {
public:
    Account(const std::string& id, double balance = 0.0);
    std::string getId() const;
    double getBalance() const;
    bool deposit(double amount);
    bool withdraw(double amount);
    bool transferTo(Account& target, double amount);
    void addTransaction(const Transaction& tx);
    size_t getTransactionCount() const;
private:
    std::string id_;
    double balance_;
    std::vector<Transaction> transactions_;
};

} // namespace banking
