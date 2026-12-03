#include "FootballTeam.hpp"
#include "TeamTypes.hpp"
#include "StadiumLock.hpp"
#include <iostream>
#include <utility>
#include <memory>
#include <vector>

using namespace FootballApp;

void organizeFriendlyMatch(FootballTeam awayTeam) {
    std::cout << "\n[Functie] Meci amical organizat cu:\n";
    awayTeam.printRoster();
}

FootballTeam createDreamTeam() {
    FootballTeam dt("Dream Team", 2);
    dt.setPlayer(0, "Salah");
    dt.setPlayer(1, "Szoboszlai");
    return dt; 
}

int main() {
    std::cout << "=== SCENARIUL 1: Creare si Incapsulare ===\n";
    FootballTeam realMadrid("Real Madrid", 2);
    realMadrid.setPlayer(0, "Vinicius Jr.");
    realMadrid.setPlayer(1, "Bellingham");
    realMadrid.printRoster();

    std::cout << "\n=== SCENARIUL 2: Testam Copy Constructorul ===\n";
    organizeFriendlyMatch(realMadrid); 
    
    std::cout << "\n[Inapoi in main] Echipa originala inca exista:\n";
    realMadrid.printRoster(); 

    std::cout << "\n=== SCENARIUL 3: Testam Move Constructorul ===\n";
    FootballTeam myUltimateTeam = createDreamTeam();
    myUltimateTeam.printRoster();

    std::cout << "\n=== SCENARIUL 4: Mutare explicita (std::move) ===\n";
    FootballTeam galacticos = std::move(realMadrid);
    
    std::cout << "\nDupa std::move:\n";
    realMadrid.printRoster(); 
    galacticos.printRoster(); 

    // ==========================================================
    // ============ ADAUGARI LUCRARILE 4 SI 5 ===================
    // ==========================================================

    std::cout << "\n=== SCENARIUL 5: Item 6 (Fara constructor default) ===\n";
    std::cout << "Linia 'FootballTeam echipaGoala;' ar da eroare la compilare din cauza '= delete'.\n";
    // FootballTeam echipaGoala; 

    std::cout << "\n=== SCENARIUL 6: Item 11 (Auto-atribuire) ===\n";
    FootballTeam liverpool("Liverpool", 2);
    liverpool.setPlayer(0, "Salah");
    liverpool.setPlayer(1, "Van Dijk");
    
    std::cout << "Executam: liverpool = liverpool;\n";
    liverpool = liverpool; 
    liverpool.printRoster();

    std::cout << "\n=== SCENARIUL 7: Item 10 & 12 (Atribuire inlantuita) ===\n";
    FootballTeam chelsea("Chelsea", 2);
    chelsea.setPlayer(0, "Palmer");
    
    FootballTeam arsenal("Arsenal", 2);
    
    std::cout << "Executam: arsenal = chelsea = liverpool;\n";
    arsenal = chelsea = liverpool;

    std::cout << "\n[Status dupa transferuri]\n";
    liverpool.printRoster();
    chelsea.printRoster();
    arsenal.printRoster();

    // ==========================================================
    // ============ ADAUGARI LUCRAREA 6 (Item 13 & 14) ==========
    // ==========================================================

    std::cout << "\n=== SCENARIUL 8: Item 13 & 14 (RAII, Smart Pointers, Copy Policy) ===\n";
    {
        // Item 13: RAII cu clasa proprie (resursa se elibereaza la iesirea din scope)
        StadiumLock anfieldLock("Anfield");
        // StadiumLock copyLock = anfieldLock; // Eroare de compilare (Item 14: = delete)

        // Item 13: std::unique_ptr (ownership exclusiv, eliberare automata)
        std::unique_ptr<FootballTeam> uniqueTeam = std::make_unique<FootballTeam>("Inter Milan", 1);
        uniqueTeam->setPlayer(0, "Lautaro");
        std::cout << "Unique ptr -> " << *uniqueTeam << "\n";

        // Item 14: std::shared_ptr (reference counting - copierea creste contorul)
        std::shared_ptr<FootballTeam> sharedTeam1 = std::make_shared<FootballTeam>("AC Milan", 1);
        sharedTeam1->setPlayer(0, "Leao");
        std::shared_ptr<FootballTeam> sharedTeam2 = sharedTeam1; // Ambii detin resursa
        std::cout << "Shared ptr use_count: " << sharedTeam1.use_count() << " (" << *sharedTeam2 << ")\n";
    } // Aici anfieldLock, uniqueTeam si sharedTeam sunt distruse automat!

    // ==========================================================
    // ============ ADAUGARI LUCRAREA 7 (Move =, Polimorfism) ===
    // ==========================================================

    std::cout << "\n=== SCENARIUL 9: Move Assignment Operator & Operator << ===\n";
    FootballTeam barcelona("Barcelona", 2);
    barcelona.setPlayer(0, "Yamal");
    barcelona.setPlayer(1, "Pedri");

    FootballTeam bayern("Bayern", 1);
    bayern.setPlayer(0, "Kane");

    // Folosim Move Assignment (=) in loc de Copy Assignment
    bayern = std::move(barcelona);
    std::cout << "Dupa Move Assignment:\n";
    std::cout << "  Sursa: " << barcelona << "\n";
    std::cout << "  Destinatie: " << bayern << "\n";

    std::cout << "\n=== SCENARIUL 10: Interfata, Mostenire si Polimorfism ===\n";
    // Vector de pointeri catre interfata ITeam (folosind unique_ptr pentru siguranta)
    std::vector<std::unique_ptr<ITeam>> tournamentTeams;
    tournamentTeams.push_back(std::make_unique<ClubTeam>("Manchester City", 2, "Premier League"));
    tournamentTeams.push_back(std::make_unique<NationalTeam>("Romania", 2, "UEFA"));

    for (const auto& team : tournamentTeams) {
        team->playMatch(); // Apel polimorfic (se apeleaza metoda fiecarei subclase)
    }

    std::cout << "\n=== SFARSIT (Se apeleaza destructorii) ===\n";
    return 0;
}