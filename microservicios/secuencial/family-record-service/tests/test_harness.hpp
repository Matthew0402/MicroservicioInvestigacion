#pragma once
#include <iostream>
#include <string>

// Arnes de pruebas minimo, sin dependencias externas. Ver README de
// software_quality/ (Tarea Experimental 1) para el motivo de agregarlo:
// el servicio no tenia ninguna prueba automatizada.
namespace tests {

inline int& failureCount() {
    static int count = 0;
    return count;
}

inline void check(bool condition, const std::string& description, const char* file, int line) {
    if (condition) {
        std::cout << "[PASS] " << description << "\n";
    } else {
        std::cout << "[FAIL] " << description << " (" << file << ":" << line << ")\n";
        failureCount()++;
    }
}

inline int finish() {
    if (failureCount() == 0) {
        std::cout << "Todas las verificaciones pasaron.\n";
        return 0;
    }
    std::cout << failureCount() << " verificacion(es) fallaron.\n";
    return 1;
}

} // namespace tests

#define CHECK(cond, desc) tests::check((cond), (desc), __FILE__, __LINE__)
