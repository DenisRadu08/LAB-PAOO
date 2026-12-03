#pragma once
#include "FootballTeam.hpp"
#include <string>
#include <iostream>

namespace FootballApp {

// Subclasa 1: Echipa de club
class ClubTeam : public FootballTeam {
private:
    std::string leagueName;

public:
    ClubTeam(const std::string& name, int size, const std::string& league)
        : FootballTeam(name, size), leagueName(league) {}

    void playMatch() const override {
        std::cout << "[ClubTeam] " << getName() << " joaca un meci in campionatul " << leagueName << ".\n";
    }

    void printRoster() const override {
        std::cout << "[Club - " << leagueName << "] ";
        FootballTeam::printRoster();
    }
};

// Subclasa 2: Echipa nationala
class NationalTeam : public FootballTeam {
private:
    std::string confederation;

public:
    NationalTeam(const std::string& name, int size, const std::string& confed)
        : FootballTeam(name, size), confederation(confed) {}

    void playMatch() const override {
        std::cout << "[NationalTeam] " << getName() << " joaca un meci international (" << confederation << ").\n";
    }

    void printRoster() const override {
        std::cout << "[Nationala - " << confederation << "] ";
        FootballTeam::printRoster();
    }
};

} // namespace FootballApp