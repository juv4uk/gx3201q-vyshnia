#!/bin/sh
# SPDX-License-Identifier: LicenseRef-VOLNOSTI
# Використання: CSKY_BIN=/шлях/до/toolchain/bin sh src/build.sh
set -eu
cd "$(dirname "$0")"
T=${CSKY_BIN:?вкажіть CSKY_BIN - теку bin крос-компілятора C-SKY}
for p in fbdump vyshnia_draw; do
    "$T/csky-linux-uclibc-gcc" -O2 -Wall -mcpu=ck610 -msoft-float -static \
        -nostdlib -ffreestanding -fno-builtin -o "$p.elf" "$p.c"
    # Ядро 2.6.27 чекає старий номер машини та прапорці ELF.
    printf '\047\000' | dd of="$p.elf" bs=1 seek=18 conv=notrunc status=none
    printf '\002\040\000\020' | dd of="$p.elf" bs=1 seek=36 conv=notrunc status=none
done
echo ГОТОВО
