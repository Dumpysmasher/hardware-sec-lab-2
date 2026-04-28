# SGX Lab Passdown

Date: 2026-04-28

## Current State
- Lab2 SGX implementation is complete in source code:
  - `docs/lab_sgx/Lab2_writeEnclave/SampleEnclave/Enclave/Enclave.edl`
  - `docs/lab_sgx/Lab2_writeEnclave/SampleEnclave/Enclave/Enclave.cpp`
  - `docs/lab_sgx/Lab2_writeEnclave/SampleEnclave/App/App.cpp`
- SIM-mode build/sign flow was validated using locally built Intel SGX source tree components.
- Runtime on this host fails with `Illegal instruction (core dumped)`.

## Root Cause on This Machine
- CPU does not expose SGX capabilities (`sgx`/`sgx_lc` flags absent).
- This host therefore cannot complete SGX hardware-mode extra credit.

## What To Move To Another Machine
- Entire repository folder.
- Optional but helpful: local SGX source tree used here (`sgx_lab/linux-sgx`) if you want the same source-based build flow.

## Recommended Target Environment
- Intel CPU model that explicitly supports SGX (do not assume newer implies SGX support).
- BIOS option for SGX enabled.
- Native Ubuntu preferred for hardware mode (WSL2 generally not suitable for SGX hardware pass-through).
- SGX software stack installed (driver/PSW or DCAP stack as required by your platform/instructions).

## Verification Checklist on Target Machine
1. Check CPU flags:
   - `grep -iE 'sgx|sgx_lc' /proc/cpuinfo`
2. Confirm SGX device/module availability:
   - `ls -l /dev/sgx*`
   - `lsmod | grep -E 'intel_sgx|isgx'`
3. Confirm BIOS SGX is enabled.

## Build/Run Quickstart (Lab2 SIM)
1. Build required SGX components from source (if using source-tree flow):
   - `make -C sdk/edger8r/linux -j4`
   - `make -C sdk/sign_tool/SignTool -j4`
   - `make -C sdk/simulation -j4`
2. Build sample enclave app:
   - `cd docs/lab_sgx/Lab2_writeEnclave/SampleEnclave`
   - `SGX_SDK=<path-to-linux-sgx> SGX_TRUSTED_LIBRARY_PATH=<path-to-linux-sgx>/lib64 SGX_LIBRARY_PATH=<path-to-linux-sgx>/lib64 make SGX_MODE=SIM SGX_DEBUG=1`
3. Run app:
   - `LD_LIBRARY_PATH=<path-to-linux-sgx>/lib64:$LD_LIBRARY_PATH ./secure_rng`

## Submission Artifacts
- `submission/Lab1_HelloEnclave.txt`
- `submission/Lab2_WriteEnclave.txt`
- `submission/Bonus_DigitalWallet.txt`
- `submission/Bonus_Hardware_1.txt`
- `submission/Bonus_Hardware_2.txt`
- `submission/Assignment_Report.md`
