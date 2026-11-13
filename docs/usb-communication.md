# Milestone 3 — USB Communication Layer

## Objective

Develop a reusable C-based USB transport layer for the Goodix GF3268 fingerprint reader (`27c6:55b4`) using libusb 1.0.

## Implementation

The implementation consists of three components:

- `include/goodix/usb.h` — USB connection structure, constants, and function declarations.
- `src/usb.c` — Device initialization, opening, configuration checks, interface claiming, and resource cleanup.
- `tools/goodix_connection.c` — Standalone connection test.

The transport layer is compiled as a static library using CMake.

## Connection Lifecycle

1. Initialize the libusb context.
2. Open the Goodix device by vendor and product ID.
3. Verify that USB configuration 1 is active.
4. Check for an attached kernel driver.
5. Claim interface 0.
6. Release the interface.
7. Close the device handle.
8. Release the libusb context.

## Validation

Run:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
sudo ./build/goodix_connection
```

**Test result:** 
```bash
=== Goodix USB Connection Test ===
[INFO] libusb initialized
[INFO] Goodix device opened
[INFO] Active USB configuration: 1
[INFO] Interface 0 claimed
[PASS] USB interface is accessible
[INFO] Interface 0 released
[INFO] USB device closed
[INFO] libusb context released
[PASS] Connection test complete
```

## Current Limitations

- No USB bulk transfers are implemented.
- No proprietary Goodix commands are transmitted.
- No device firmware or security configuration is modified.
- No fingerprint capture, enrollment, or verification functionality is implemented.
- Device opening currently returns a generic failure when the sensor cannot be opened.

## Next Steps

Investigate the existing Goodix protocol implementation and design a controlled, testable USB transfer interface.