# Phytium Standalone SDK v0.0.1 ChangeLog

Change Log since init

## Baremetal

### add aarch32 & aarch64 example

- aarch32_hello_world: hello world run in ft2000-4/e2000
- aarch32_qemu_debug: hello world and step debug in qemu
- aarch32_timer_irq: run with generic timer tick irq
- aarch32_cache_mmu_wr: run with cache (L1/L2/L3) and mmu enabled
- aarch32_uart_irq: run with uart tx and rx irq 
- aarch64_uart_irq_send: run with uart tx and rx irq in aarch64

## BSP

- support armv8 aarch32/aarch64
- support platform FT2000-4/E2000/Qemu-AARCH32
- support cache and mmu
- support irq, system trap
- support generic timer
- support assert and debug trace
- support early uart print during system init
- support system error coding

## Lib
- support c standard lib
- support c no standard lib
- add kconfiglib to support menuconfig

## Make
- add basic compile scripts, 'complier.mk' 'ld.mk'
- add compile info print script, 'buildinfo.mk'
- add menuconfig setting script, 'preconfig.mk'
- add source code export script, 'packsource.mk'

## Scripts

- add sdk install and register script, 'export.sh'
- add utility script