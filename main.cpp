#include <iostream>
#include <iomanip>
#include <vector>

// Declaramos las funciones externas de Assembly
extern "C" {
    unsigned char leer_byte_memoria(void* addr);
    void leer_registros(unsigned long long* regs);
}

void mostrar_estado_cpu() {
    unsigned long long regs[8]; // Array para RAX, RBX, RCX, RDX, RSI, RBP, RSP, RFLAGS
    leer_registros(regs);

    const char* nombres[] = {"RAX", "RBX", "RCX", "RDX", "RSI", "RBP", "RSP", "FLAGS"};
    
    std::cout << "\n=== ESTADO INTERNO DEL PROCESADOR INTEL ===\n";
    for(int i = 0; i < 8; i++) {
        std::cout << nombres[i] << ": 0x" << std::hex << std::setw(16) << std::setfill('0') << regs[i] << "\n";
    }
}

void volcado_memoria(void* inicio, int bytes) {
    unsigned char* ptr = (unsigned char*)inicio;
    std::cout << "\n=== VOLCADO DE MEMORIA RAM (DIRECCIÓN: " << inicio << ") ===\n";
    
    for (int i = 0; i < bytes; i++) {
        // Usamos Assembly para leer el byte directamente
        int valor = leer_byte_memoria(ptr + i);
        
        std::cout << std::hex << std::setw(2) << std::setfill('0') << valor << " ";
        if ((i + 1) % 16 == 0) std::cout << "\n";
    }
    std::cout << std::dec << "\n";
}

int main() {
    // 1. Ver registros antes de hacer nada
    mostrar_estado_cpu();

    // 2. Ver una variable en la memoria RAM
    const char* secreto = "Assembly es Poder";
    volcado_memoria((void*)secreto, 32);

    return 0;
}