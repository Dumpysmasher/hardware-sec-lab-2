#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "sgx_trts.h"
#include "Enclave_t.h"

namespace {
const int kInitialBalance = 1000;
const size_t kMaxTransactions = 128;

struct Transaction {
	bool is_deposit;
	int amount;
};

static int wallet_balance = kInitialBalance;
static Transaction wallet_transactions[kMaxTransactions];
static size_t wallet_transaction_count = 0;

void append_transaction(bool is_deposit, int amount) {
	if (wallet_transaction_count < kMaxTransactions) {
		wallet_transactions[wallet_transaction_count].is_deposit = is_deposit;
		wallet_transactions[wallet_transaction_count].amount = amount;
		wallet_transaction_count++;
	}
}
}  // namespace

/** Securely generate a random number inside the enclave. */
int ecall_gen_random_number() {
	unsigned int random_number = 0;
	sgx_status_t status = sgx_read_rand((unsigned char *)&random_number, sizeof(random_number));
	if (status != SGX_SUCCESS) {
		return -1;
	}

	return (int)random_number;
}

int ecall_wallet_deposit(int amount) {
	if (amount <= 0) {
		return -1;
	}

	if (wallet_balance > INT_MAX - amount) {
		return -2;
	}

	wallet_balance += amount;
	append_transaction(true, amount);
	return 0;
}

int ecall_wallet_pay(int amount) {
	if (amount <= 0) {
		return -1;
	}

	if (amount > wallet_balance) {
		return -2;
	}

	wallet_balance -= amount;
	append_transaction(false, amount);
	return 0;
}

void ecall_wallet_view_balance() {
	char message[64] = {0};
	snprintf(message, sizeof(message), "Current Balance: %d", wallet_balance);
	ocall_wallet_print(message);
}

void ecall_wallet_view_transactions() {
	if (wallet_transaction_count == 0) {
		ocall_wallet_print("No transactions recorded.");
		return;
	}

	ocall_wallet_print("Recent Transactions:");

	size_t start = 0;
	if (wallet_transaction_count > 3) {
		start = wallet_transaction_count - 3;
	}

	for (size_t i = start; i < wallet_transaction_count; i++) {
		char message[64] = {0};
		if (wallet_transactions[i].is_deposit) {
			snprintf(message, sizeof(message), "Deposit: %d", wallet_transactions[i].amount);
		} else {
			snprintf(message, sizeof(message), "Pay: %d", wallet_transactions[i].amount);
		}
		ocall_wallet_print(message);
	}
}
