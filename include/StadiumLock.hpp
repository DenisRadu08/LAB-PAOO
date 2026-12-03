#pragma once
#include <string>
#include <iostream>
#include <semaphore>
#include <cstddef>

namespace FootballApp {

// Lucrarea 6 - Item 13 & 14: Clasa RAII pentru blocarea unei resurse unice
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

// Lucrarea 8: Wrapper RAII pentru std::counting_semaphore
// Apeleaza acquire() in constructor si release() automat in destructor
template <std::ptrdiff_t MaxCount>
class SemaphoreGuard {
private:
    std::counting_semaphore<MaxCount>& sem;

public:
    explicit SemaphoreGuard(std::counting_semaphore<MaxCount>& s) : sem(s) {
        sem.acquire();
    }

    ~SemaphoreGuard() {
        sem.release();
    }

    SemaphoreGuard(const SemaphoreGuard&) = delete;
    SemaphoreGuard& operator=(const SemaphoreGuard&) = delete;
};

} // namespace FootballApp