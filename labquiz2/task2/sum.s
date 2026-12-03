; sum.s -- sum of an array, unrolled by 4.                        (TODO)
;
; Compute s = a[0] + a[1] + ... + a[N-1] with a loop that handles 4
; elements per iteration. N is a multiple of 4, N >= 4.
; When your code reaches the end block, r5 must hold the total.

        .data
n:      .word 8                  ; N, the number of elements
s:      .space 8                 ; the sum, written by the program
a:      .word 11, 48, 85, 122, 159, 196, 233, 270
guard:  .word 1000000, 1000000   ; not part of a: a loop that reads past the end adds these

        .text
        ; ---- setup: DO NOT EDIT ----
        ld    r4, n(r0)          ; r4 = N, the number of elements left
        daddi r1, r0, a          ; r1 -> a[0]
        dadd  r5, r0, r0         ; r5 = 0, the total
        ; ---- end of setup ----

        ; TODO
        ; ensure your final answer sits in r5 at the end of the code block

        daddi r6,r0,0
        daddi r7,r0,0
        daddi r8,r0,0
        daddi r9,r0,0

        ; a register which has max value of r1
        dsll r4,r4,3
        dadd r4,r1,r4

loopy:
        ; beq r4,r0,end
        ld r2, 0(r1)
        ld r3, 8(r1)
        ld r10, 16(r1)
        ld r5, 24(r1)

        daddi r1,r1,32

        dadd r6,r6,r2
        dadd r7,r7,r3
        dadd r8,r8,r10
        dadd r9,r9,r5

        ;branch to jump back
        ; j loopy   ;branch delay
        bne r1,r4,loopy

end:

        dadd r5,r6,r7
        dadd r5,r5,r8
        dadd r5,r5,r9

        ; ---- end: DO NOT EDIT ----
        sd    r5, s(r0)          ; s = total
        syscall 0                ; stop the simulator
