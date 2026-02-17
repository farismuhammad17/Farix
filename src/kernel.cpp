/*
-----------------------------------------------------------------------
Copyright (C) 2026 Faris Muhammad

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
-----------------------------------------------------------------------
*/

#include "../include/pmm.h"
#include "../include/vmm.h"
#include "../include/heap.h"
#include "../include/io.h"
#include "../include/idt.h"
#include "../include/pic.h"
#include "../include/terminal.h"
#include "../include/multiboot.h"

extern "C" void kernel_main(uint32_t magic, multiboot_info* mbi) {
    init_terminal();

    init_pmm(mbi);
    init_vmm();
    init_heap();

    if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        echo("OS Error: Invalid Multiboot Magic Number");
        while(1) { asm volatile("hlt"); }
    }

    init_idt();
    pic_remap();

    // Enable interrupts
    asm volatile("sti");

    echo("Initialized Kernel");

    // The OS must NEVER die.
    // Interrupts take back control from this loop whenever
    // they are called, so the OS is never stuck in the
    // while loop forever.
    while (1) {};
}
