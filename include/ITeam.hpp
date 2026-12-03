#pragma once

namespace FootballApp {

// Lucrarea 7: Interfata (clasa pur abstracta)
class ITeam {
public:
    // Functie pur virtuala - obliga clasele derivate sa o implementeze
    virtual void playMatch() const = 0;

    // Destructor virtual obligatoriu pentru polimorfism
    virtual ~ITeam() = default;
};

} // namespace FootballApp