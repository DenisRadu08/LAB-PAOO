#pragma once
#include "ITeam.hpp"
#include <string>
#include <iostream>

namespace FootballApp {

class FootballTeam : public ITeam {
private:
    std::string teamName;
    int squadSize;
    std::string* players;

public:
    // --- Lucrarea 4 ---
    // Item 6: Interzicem explicit constructorul default generat de compilator
    FootballTeam() = delete;

    // Item 4 & 5: Constructor (initializat corect) si Destructor virtual
    FootballTeam(const std::string& name, int size);
    virtual ~FootballTeam();

    // cerinta 5 / Item 12: suprascrierea copy constructorului
    FootballTeam(const FootballTeam& other);

    // cerinta 6: crearea unui move constructor
    FootballTeam(FootballTeam&& other) noexcept;

    // --- Lucrarea 5 & Lucrarea 7 (Supraincarcare operatori) ---
    // Copy assignment operator (Item 10, 11, 12)
    FootballTeam& operator=(const FootballTeam& rhs);

    // Lucrarea 7: Move assignment operator
    FootballTeam& operator=(FootballTeam&& rhs) noexcept;

    // Lucrarea 7: Supraincarcare operator << pentru afisare rapida
    friend std::ostream& operator<<(std::ostream& os, const FootballTeam& team);

    // Lucrarea 7: Implementarea functiei pur virtuale din interfata ITeam
    void playMatch() const override;

    // Metode pentru incapsulare
    void setPlayer(int index, const std::string& playerName);
    virtual void printRoster() const;
    std::string getName() const;
};

} // namespace FootballApp