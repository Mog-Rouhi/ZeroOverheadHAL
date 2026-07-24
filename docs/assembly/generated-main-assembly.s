main:
        ldr     r1, .L8
        ldr     r2, .L8+4
        ldr     r3, [r1, #2096]
        orr     r3, r3, #1
        str     r3, [r1, #2096]
        ldr     r3, [r2]
        bic     r3, r3, #3072
        orr     r3, r3, #1024
        str     r3, [r2]
.L4:
        ldr     r1, [r2, #20]
        ldr     r3, .L8+8
        orr     r1, r1, #32
        str     r1, [r2, #20]
.L2:
        nop
        subs    r3, r3, #1
        bne     .L2
        ldr     r1, [r2, #20]
        ldr     r3, .L8+8
        bic     r1, r1, #32
        str     r1, [r2, #20]
.L3:
        nop
        subs    r3, r3, #1
        bne     .L3
        b       .L4
.L8:
        .word   1073885184
        .word   1073872896
        .word   100000
