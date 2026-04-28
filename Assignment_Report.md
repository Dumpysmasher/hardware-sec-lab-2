# ECE 455/565 Lab2 SGX Assignment Report

Date: 2026-04-28
Workspace: /home/clanka/projects/hw_sec/labs/lab2/hardware-sec-lab-2

## 1) Lab1 HelloEnclave (Simulation)
Status: Not completed in this repository snapshot.

Reason:
- `Lab1_HelloEnclave` directory is not present in the provided workspace.

Expected commands once folder is available:
- `cd Lab1_HelloEnclave`
- `make SGX_MODE=SIM`
- `./app`

Reference output file:
- `Lab1_HelloEnclave.txt`

## 2) Lab2 WriteEnclave (Simulation)
Status: Build/sign completed; runtime blocked by host environment.

Implemented:
- Secure RNG ECALL inside enclave (`ecall_gen_random_number`).
- SGX digital wallet ECALL/OCALL implementation (bonus requirements integrated into sample).

Commands used:
- `make -C /home/clanka/projects/hw_sec/labs/lab2/sgx_lab/linux-sgx/sdk/edger8r/linux -j4`
- `make -C /home/clanka/projects/hw_sec/labs/lab2/sgx_lab/linux-sgx/sdk/sign_tool/SignTool -j4`
- `make -C /home/clanka/projects/hw_sec/labs/lab2/sgx_lab/linux-sgx/sdk/simulation -j4`
- `cd docs/lab_sgx/Lab2_writeEnclave/SampleEnclave`
- `SGX_SDK=/home/clanka/projects/hw_sec/labs/lab2/sgx_lab/linux-sgx SGX_TRUSTED_LIBRARY_PATH=/home/clanka/projects/hw_sec/labs/lab2/sgx_lab/linux-sgx/lib64 SGX_LIBRARY_PATH=/home/clanka/projects/hw_sec/labs/lab2/sgx_lab/linux-sgx/lib64 make SGX_MODE=SIM SGX_DEBUG=1`

Observed build output highlights:
- `LINK => secure_rng`
- `LINK => enclave.so`
- `SIGN => enclave.signed.so`

Runtime command:
- `LD_LIBRARY_PATH=/home/clanka/projects/hw_sec/labs/lab2/sgx_lab/linux-sgx/lib64:$LD_LIBRARY_PATH ./secure_rng`

Runtime result:
- `Illegal instruction (core dumped)`

Reference output file:
- `Lab2_WriteEnclave.txt`

## 3) Bonus: Digital Wallet
Status: Implemented and build-verified.

Implemented features:
- Initial balance stored in enclave: `1000`
- Transaction log stored in enclave memory
- ECALLs:
  - `ecall_wallet_deposit(int amount)`
  - `ecall_wallet_pay(int amount)`
  - `ecall_wallet_view_balance()`
  - `ecall_wallet_view_transactions()`
- OCALL:
  - `ocall_wallet_print(const char *message)`
- App invokes all wallet ECALLs for functional validation.

Result:
- Compile/link/sign succeed.
- Runtime blocked by same host `Illegal instruction` issue.

Reference output file:
- `Bonus_DigitalWallet.txt`

## 4) Bonus: Hardware Mode
### 4.1 HelloEnclave hardware mode
Status: Not completed.

Blockers:
- `Lab1_HelloEnclave` source missing in snapshot.
- Hardware mode requires SGX-capable CPU, BIOS SGX enabled, and PSW/driver setup.

Reference output file:
- `Bonus_Hardware_1.txt`

### 4.2 RNG/Wallet hardware mode
Status: Not completed.

Blockers:
- Hardware prerequisites not satisfied in this environment (SGX hardware + BIOS + PSW/driver).

Reference output file:
- `Bonus_Hardware_2.txt`

## 5) Files Modified for Lab2 Implementation
- `docs/lab_sgx/Lab2_writeEnclave/SampleEnclave/Enclave/Enclave.edl`
- `docs/lab_sgx/Lab2_writeEnclave/SampleEnclave/Enclave/Enclave.cpp`
- `docs/lab_sgx/Lab2_writeEnclave/SampleEnclave/App/App.cpp`

## 6) Notes
- Missing build assets (`Enclave.config.xml`, `Enclave.lds`, signing key) were restored/generated to complete enclave build/sign flow in this environment.
- Individual required submission logs remain in their assignment-named files.

## 7) Passdown
- A repo handoff note is included at `submission/PASSDOWN.md`.
- It captures environment limitations on this machine, SGX hardware prerequisites, and a migration checklist for running on another host.
