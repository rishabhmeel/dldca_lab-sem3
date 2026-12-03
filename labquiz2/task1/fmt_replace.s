    global fmt_replace

section .text

; fmt_replace(const char* fmt{rdi}, const char* arg{rsi},
;             char* out{rdx}, size_t cap{rcx}) -> size_t{rax}
;
; Copies fmt into out, writing the whole string arg in place of every '%'.
; out has room for cap bytes, and one of them is needed for the final NUL,
; so at most cap - 1 characters are written. Returns how many were written.
;
; Outline:
;   n = 0; if cap is 0, return 0 without writing anything
;   for each character c of fmt (stop at the NUL):
;       c != '%': copy c to out[n], n++
;       c == '%': copy each character of arg to out[n], n++
;       stop as soon as out holds cap - 1 characters
;   out[n] = 0, return n
filler:
    push rbx
.loopy:
    movzx ebx, byte[rsi+8*rbp]
    cmp rbx,0 ;if null encounter
    je .thisend

    inc rbp ; if n==cap-1 so increasing n to compare
    cmp rbp,rcx
    jne .notcomback
    ret
.notcomback:
    dec rbp ; making n normal again
    mov [rdx+8*rbp], bl ;store char in outbuf
    inc rbp
    jmp .loopy

.thisend:
    pop rbx
    ret

fmt_replace:
    ; TODO
    cmp rcx,0
    jne .funct
    xor rax,rax
    ret
.funct:
    push rbx
    push rbp
    push rsp
    xor rax,rax
    xor rbp,rbp ;counter 0
.loop:
    cmp rbp,rcx ; if n==cap
    jae .end

    movzx ebx, byte[rdi+8*rbp]
    cmp rbx,0 ;if null encounter
    je .end
    cmp rbx, 37
    jne .comback
    call filler
.comback:
    inc rbp ; if n==cap-1 so increasing n to compare
    cmp rbp,rcx
    je .end ; rechecking to exit this loop too
    dec rbp ; making n normal again
    mov [rdx+8*rbp], bl ;store char in outbuf
    inc rbp
    jmp .loop

.end:
    mov rax,rbp
    inc rbp
    xor rbx,rbx
    mov [rdx+8*rbp], bl ;store char in outbuf

    pop rsp
    pop rbp
    pop rbx
    
    ret
