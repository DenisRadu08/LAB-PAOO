#pragma once
#include <string>
#include <iostream>

namespace FootballApp {

// Lucrarea 6 - Item 13: Use objects to manage resources (RAII)
// Lucrarea 6 - Item 14: Think carefully about copying behavior in resource-managing classes
// Aceasta clasa blocheaza accesul pe stadion in constructor si il elibereaza automat in destructor.
// Copierea este interzisa explicit (= delete) pentru ca doua obiecte nu pot detine acelasi lock.
class StadiumLock {
private:
    std::string stadiumName;

public:
    explicit StadiumLock(const std::string& name) : stadiumName(name) {
        std::cout << "[RAII - Item 13] Stadionul '" << stadiumName << "' a fost rezervat (Lock activat).\n";
    }

    ~StadiumLock() {
        std::cout << "[RAII - Item 13] Stadionul '" << stadiumName << "' a fost eliberat automat (Unlock).\n";
    }

    // Item 14: Interzicem copierea unui obiect care gestioneaza o resursa unica
    StadiumLock(const StadiumLock&) = delete;
    StadiumLock& operator=(const StadiumLock&) = delete;
};

} // namespace FootballApp