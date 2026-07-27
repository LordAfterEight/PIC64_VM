# TestVM Roadmap — PIC64GX1000-C/VCF Board Emulation

Written by Grok 4.5, 2026-07-27

## Target platform

### SoC (PIC64GX1000 class)

- 4× SiFive U54 application harts (RV64GC)
- 1× SiFive E51 monitor hart (RV64IMAC)
- ~600 MHz class core frequency
- 32-bit DDR4/LPDDR4 memory interface (FCV package SKU)
- On-die peripherals: PCIe Gen2 root port, Ethernet MAC(s), USB OTG, multi-mode UARTs, CAN, SD/SDIO, QSPI, I2C/SPI/GPIO, security blocks
- Physical memory map: boot windows, DRAM, interrupt controllers, peripheral register apertures

### Board (C/VCF-based)

- Board-level DRAM size and base address
- Console UART assignment
- SD and/or QSPI boot media
- Reset and clock configuration for bring-up
- Optional Ethernet PHY

## Goals and features by phase

### Phase 0 — Bus and memory

- 64-bit physical address space
- Load and store widths of 8, 16, 32, and 64 bits
- Little-endian guest memory view
- Region-based (sparse) memory model
- Defined behavior for unmapped accesses

### Phase 1 — Single RV64 hart (M-mode)

- General-purpose registers `x0`–`x31` (`x0` hardwired to zero)
- Program counter and machine-mode privilege
- RV64I instruction decode and execute; M and C extensions
- Machine CSRs: `mstatus`, `mtvec`, `mepc`, `mcause`, `mie`, `mip`, `mhartid`, `misa`, and trap-related state
- Fetch–decode–execute loop with illegal-instruction and trap handling

### Phase 2 — Memory regions and binary load

- Explicit DRAM and boot/ROM memory regions
- Host-side ELF and/or raw image loader into guest physical memory
- Configurable reset vector and initial PC

### Phase 3 — UART and timer

- UART MMIO with a documented register map (SiFive UART or 16550-like subset)
- Host-visible console output; optional console input
- CLINT-style `mtime` and `mtimecmp`
- Timer interrupt delivery to the hart

### Phase 4 — PIC64GX platform and board profile

- PIC64GX1000-oriented physical address map (DRAM, UART, CLINT/PLIC placeholders, boot window)
- C/VCF board profile: 32-bit DDR, default DRAM geometry, console UART
- Central IRQ index table for platform devices
- Assembled system: hart, map, DRAM, UART, and timer

### Phase 5 — PLIC, peripheral stubs, multi-hart

- PLIC-style priority, enable, claim, and complete
- Minimal MMIO for QSPI, SD host, GPIO, and related controllers
- Multiple harts with per-hart architectural state and `mhartid`
- Shared memory; RV64A atomics where required by guests
- Inter-hart interrupt and hart park/release

### Phase 6 — Boot path

- Firmware image placement (FSBL, OpenSBI, U-Boot, or custom) at defined physical addresses
- SD and/or QSPI boot media model, or host image injection
- Optional device-tree blob placement in guest memory
- Multi-hart reset sequence (hart 0 entry; other harts parked or started per config)

### Phase 7 — Full guest stacks

- Supervisor mode, `satp`, and virtual memory
- SBI surface for OpenSBI
- U-Boot and/or Linux with a device tree matching the emulated map
- Block and/or network devices for root filesystem or networking

## Feature inventory

| Subsystem | Features |
|-----------|----------|
| Bus | 64-bit PA, multi-width access, little-endian, region routing |
| Memory | DRAM, ROM/boot window, sparse backing |
| CPU | RV64I/M/A/C/G as required per hart type; traps; multi-hart |
| CSRs | M-mode baseline; S-mode and `satp` in later phases |
| Interrupts | CLINT timer/IPI; PLIC device IRQs |
| UART | Console MMIO, host I/O |
| Storage boot | QSPI and/or SD host |
| Platform | PIC64GX map constants; C/VCF board config |
| Boot | Image load, reset vectors, optional DTB |
| Guests | OpenSBI, U-Boot, Linux |

## Milestones

- [ ] Multi-width 64-bit bus with region-based RAM
- [ ] Single hart executes RV64I bare metal
- [ ] Load ELF/raw image and run from reset vector
- [ ] Guest console output via UART MMIO
- [ ] Timer interrupt
- [ ] PIC64GX address map and C/VCF board config
- [ ] Second hart with shared memory
- [ ] PLIC device IRQ path
- [ ] Boot firmware console banner
- [ ] U-Boot or Linux on the model
