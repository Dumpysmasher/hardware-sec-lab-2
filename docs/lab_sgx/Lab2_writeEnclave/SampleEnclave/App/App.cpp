#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "sgx_urts.h"
#include "Enclave_u.h"

// Enclave ID
sgx_enclave_id_t global_eid = 0;

void ocall_wallet_print(const char *message) {
    printf("%s\n", message);
}

/**
 * Initialize an SGX enclave.
 * @return error state
 */
int initialize_enclave(void) {
    sgx_status_t state = SGX_ERROR_UNEXPECTED;

    char enclavefile[256];
    getcwd(enclavefile, sizeof(enclavefile));
    strcat(enclavefile, "/enclave.signed.so");

    state = sgx_create_enclave(enclavefile, SGX_DEBUG_FLAG, NULL, NULL, &global_eid, NULL);

    if (state != SGX_SUCCESS) {
        printf("Can not create enclave, error-code: %d\n", state);
        return -1;
    }

    return 0;
}

/**
 * Main application.
 */
int SGX_CDECL main() {
    int random_number;
    int op_result = 0;

    if (initialize_enclave() != 0) {
        return -1;
    }

    sgx_status_t state = ecall_gen_random_number(global_eid, &random_number);
    if (state != SGX_SUCCESS) {
        printf("Can not run enclave call, error-code: %d\n", state);
        sgx_destroy_enclave(global_eid);
        return -1;
    }

    printf("Random Number: %d\n", random_number);

    state = ecall_wallet_deposit(global_eid, &op_result, 200);
    if (state != SGX_SUCCESS || op_result != 0) {
        printf("Deposit failed, sgx_status=%d, op_result=%d\n", state, op_result);
        sgx_destroy_enclave(global_eid);
        return -1;
    }

    state = ecall_wallet_pay(global_eid, &op_result, 50);
    if (state != SGX_SUCCESS || op_result != 0) {
        printf("Pay failed, sgx_status=%d, op_result=%d\n", state, op_result);
        sgx_destroy_enclave(global_eid);
        return -1;
    }

    state = ecall_wallet_view_balance(global_eid);
    if (state != SGX_SUCCESS) {
        printf("View balance failed, sgx_status=%d\n", state);
        sgx_destroy_enclave(global_eid);
        return -1;
    }

    state = ecall_wallet_view_transactions(global_eid);
    if (state != SGX_SUCCESS) {
        printf("View transactions failed, sgx_status=%d\n", state);
        sgx_destroy_enclave(global_eid);
        return -1;
    }

    sgx_destroy_enclave(global_eid);
    return 0;
}

