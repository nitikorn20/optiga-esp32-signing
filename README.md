# Part 2: Hardware-Protected Digital Signatures

**Sign commands securely - hardware-protected ECDSA without exposing private keys**

> **Part of 3** | [← Back to Tutorial Hub](https://github.com/nitikorn20/optiga-esp32-connectivity-tutorials)

[![Platform](https://img.shields.io/badge/Platform-ESP32-blue)]()

---

## What You'll Build

A self-contained demo that:
- ✅ Runs on ESP32 with OPTIGA™ Trust M
- ✅ Shows hardware-rooted security on serial output
- ✅ Requires no cloud or external tools

---

## Quick Start (ESP-IDF)

### Prerequisites

**Hardware:**
- ESP32 DevKit (ESP32-WROOM / ESP32-DevKitC)
- OPTIGA™ Trust M Shield2Go (or Trust M breakout)

**Software:**
- ESP-IDF v5.x (tested with v5.4.1)
- Serial terminal (115200 baud, 8N1)

### Build and Flash

```bash
idf.py set-target esp32
idf.py build
idf.py -p COM7 flash
idf.py monitor
```

---

## Expected Output (Excerpt)

**Note:** The ECDSA signature changes on every run because OPTIGA uses a random nonce for signing.

```
I (321) main_task: Started on CPU0
I (331) main_task: Calling app_main()
I (331) SIGN_MAIN: ==============================
I (331) SIGN_MAIN: OPTIGA Trust M - Signing
I (331) SIGN_MAIN: ESP32 Demo
I (331) SIGN_MAIN: ==============================
I (341) SIGN_MAIN: Initializing OPTIGA Trust M...
I (441) pal_os_event: Init : Create Timer
I (441) pal_os_event: Init : Create Timer successful
[optiga util]     : OPTIGA Trust initialization
[optiga util]     : OPTIGA Trust initialization
I (481) pal_i2c: Initialize pal_i2c_init
I (481) pal_i2c: init successful
[optiga util]     : optiga_util_write_data successful
[optiga util]     : optiga_util_write_data successful
[optiga util]     : OPTIGA Trust initialization is successful
[optiga util]     : OPTIGA Trust initialization is successful
I (1451) SIGN_DEMO: [2] Hardware-protected ECDSA signing
I (1611) SIGN_DEMO: Signature (69 bytes):
I (1611) SIGN_DEMO: 02 20 7b 84 13 38 d0 88 d9 d6 ac fb 8f 96 32 e2
I (1611) SIGN_DEMO: 82 5b 0d bc 9e 6e 41 b4 51 95 51 24 59 f9 db b6
I (1611) SIGN_DEMO: 6d 03 02 21 00 de 1b a4 bc 81 74 df 09 72 0b 9a
I (1621) SIGN_DEMO: 13 56 ce 78 6b 0f 8f e6 b5 ca 5a fd d7 e5 2d eb
I (1621) SIGN_DEMO: 2c de 47 ab d1
I (1621) SIGN_MAIN: Demo completed.
```

---

## Config Options (Code)

You can control the demo behavior from `main/optiga_demo_signing.c`:

- `OPTIGA_SIGNING_KEY_SLOT`
  - OPTIGA key slot used for ECDSA signing (default: `CONFIG_OPTIGA_TRUST_M_PRIVKEY_SLOT`).

## Flow (Signing Demo)

```mermaid
flowchart TD
  A[ESP32 boots] --> B[Initialize OPTIGA Trust M]
  B --> C[Compute message digest]
  C --> D[OPTIGA signs digest - ECDSA]
  D --> E[Print signature]
```

## Real-World Flow (Device → Server)

```mermaid
sequenceDiagram
  participant Device as ESP32 + OPTIGA
  participant Server as Backend/Cloud

  Device->>Device: Build payload + nonce
  Device->>Device: OPTIGA signs digest (ECDSA)
  Device-->>Server: payload + signature
  Server->>Server: Verify signature with public key/cert
  Server-->>Device: Accept or reject command/data
```

## How It Works (ESP32 + OPTIGA)

- ESP32 communicates with OPTIGA Trust M over I2C
- OPTIGA stores keys/certificates in hardware
- Sensitive operations are performed inside OPTIGA

---

## Summary (In One Sentence)

**Device signs with OPTIGA; server verifies with the device's public key/certificate.**

## Project Notes

- This demo is intentionally minimal and self-contained
- For deeper OPTIGA features, see the Tutorial Hub resources
