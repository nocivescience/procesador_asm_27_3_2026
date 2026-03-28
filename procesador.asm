section .text
bits 64
global leer_registros
global leer_byte_memoria

; --- Función: leer_byte_memoria ---
; RDI: Dirección de memoria a leer
leer_byte_memoria:
    xor rax, rax
    mov al, [rdi]       ; Lee 1 byte de la dirección en RDI
    ret

; --- Función: leer_registros ---
; RDI: Puntero a un array de 64 bits (long long) en C++
leer_registros:
    ; Guardamos los valores actuales de los registros en el array de C++
    mov [rdi], rax      ; Posición 0
    mov [rdi + 8], rbx  ; Posición 1
    mov [rdi + 16], rcx ; Posición 2
    mov [rdi + 24], rdx ; Posición 3
    mov [rdi + 32], rsi ; Posición 4
    mov [rdi + 40], rbp ; Posición 5
    mov [rdi + 48], rsp ; Posición 6
    
    ; Para leer el RFLAGS (estado del sistema)
    pushfq              ; Mete RFLAGS a la pila
    pop rax             ; Saca RFLAGS a RAX
    mov [rdi + 56], rax ; Posición 7
    ret