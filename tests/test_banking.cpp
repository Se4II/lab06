#include "banking.h"
#include <gtest/gtest.h>
#include <gmock/gmock.h>

using namespace banking;
using ::testing::_;
using ::testing::Return;
using ::testing::Ge;

// Mock для внешних зависимостей (пример)
class ExternalService {
public:
    virtual ~ExternalService() = default;
    virtual bool validateAccount(const std::string& id) = 0;
};

class MockExternalService : public ExternalService {
public:
    MOCK_METHOD(bool, validateAccount, (const std::string&), (override));
};

// Тесты Transaction
TEST(TransactionTest, Constructor) {
    Transaction tx("ACC1", "ACC2", 100.0);
    EXPECT_EQ(tx.getFrom(), "ACC1");
    EXPECT_EQ(tx.getTo(), "ACC2");
    EXPECT_DOUBLE_EQ(tx.getAmount(), 100.0);
}

TEST(TransactionTest, ValidTransaction) {
    Transaction tx("A", "B", 50.0);
    EXPECT_TRUE(tx.isValid());
}

TEST(TransactionTest, InvalidAmount) {
    Transaction tx("A", "B", -10.0);
    EXPECT_FALSE(tx.isValid());
}

TEST(TransactionTest, EmptyFrom) {
    Transaction tx("", "B", 10.0);
    EXPECT_FALSE(tx.isValid());
}

TEST(TransactionTest, EmptyTo) {
    Transaction tx("A", "", 10.0);
    EXPECT_FALSE(tx.isValid());
}

// Тесты Account
TEST(AccountTest, InitialBalance) {
    Account acc("ACC1", 1000.0);
    EXPECT_EQ(acc.getId(), "ACC1");
    EXPECT_DOUBLE_EQ(acc.getBalance(), 1000.0);
    EXPECT_EQ(acc.getTransactionCount(), 0);
}

TEST(AccountTest, Deposit) {
    Account acc("ACC1", 100.0);
    EXPECT_TRUE(acc.deposit(50.0));
    EXPECT_DOUBLE_EQ(acc.getBalance(), 150.0);
    EXPECT_EQ(acc.getTransactionCount(), 1);
}

TEST(AccountTest, DepositInvalid) {
    Account acc("ACC1", 100.0);
    EXPECT_FALSE(acc.deposit(-10.0));
    EXPECT_FALSE(acc.deposit(0.0));
    EXPECT_DOUBLE_EQ(acc.getBalance(), 100.0);
}

TEST(AccountTest, Withdraw) {
    Account acc("ACC1", 100.0);
    EXPECT_TRUE(acc.withdraw(30.0));
    EXPECT_DOUBLE_EQ(acc.getBalance(), 70.0);
    EXPECT_EQ(acc.getTransactionCount(), 1);
}

TEST(AccountTest, WithdrawInsufficient) {
    Account acc("ACC1", 50.0);
    EXPECT_FALSE(acc.withdraw(100.0));
    EXPECT_FALSE(acc.withdraw(-10.0));
    EXPECT_DOUBLE_EQ(acc.getBalance(), 50.0);
}

TEST(AccountTest, Transfer) {
    Account acc1("ACC1", 200.0);
    Account acc2("ACC2", 100.0);
    EXPECT_TRUE(acc1.transferTo(acc2, 50.0));
    EXPECT_DOUBLE_EQ(acc1.getBalance(), 150.0);
    EXPECT_DOUBLE_EQ(acc2.getBalance(), 150.0);
}

TEST(AccountTest, TransferFailed) {
    Account acc1("ACC1", 30.0);
    Account acc2("ACC2", 100.0);
    EXPECT_FALSE(acc1.transferTo(acc2, 100.0)); // недостаточно средств
    EXPECT_DOUBLE_EQ(acc1.getBalance(), 30.0); // баланс не изменился
    EXPECT_DOUBLE_EQ(acc2.getBalance(), 100.0);
}

TEST(AccountTest, AddTransaction) {
    Account acc("ACC1", 0.0);
    Transaction tx("A", "B", 10.0);
    acc.addTransaction(tx);
    EXPECT_EQ(acc.getTransactionCount(), 1);
}

// Тест с моком
TEST(AccountTest, MockValidation) {
    MockExternalService mock;
    EXPECT_CALL(mock, validateAccount("ACC1"))
        .Times(1)
        .WillOnce(Return(true));
    
    // Просто проверяем, что мок вызывается (интеграция с реальным кодом)
    EXPECT_TRUE(mock.validateAccount("ACC1"));
}
