#include "FootballTeam.hpp"
#include "TeamTypes.hpp"
#include "StadiumLock.hpp"
#include <iostream>
#include <utility>
#include <memory>
#include <vector>
#include <thread>
#include <mutex>
#include <semaphore>
#include <chrono>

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

// Lucrarea 8: Functie rulata pe fire de executie paralele
// Foloseste semafor RAII (max 2 echipe simultan pe teren), mutex RAII pentru cout si shared_ptr
void trainingSession(int sessionId,
                     std::shared_ptr<FootballTeam> team,
                     std::counting_semaphore<2>& pitchSemaphore,
                     std::mutex& printMutex) {
    // Semafor RAII: blocheaza un loc pe teren; il elibereaza automat la iesirea din functie
    SemaphoreGuard<2> semGuard(pitchSemaphore);

    {
        // Mutex RAII: protejeaza afisarea in consola impotriva intercalarii
        std::lock_guard<std::mutex> lock(printMutex);
        std::cout << "[Thread " << sessionId << "] " << team->getName()
                  << " a intrat pe terenul de antrenament (use_count=" << team.use_count() << ").\n";
    }

    // Simulam durata antrenamentului
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cout << "[Thread " << sessionId << "] " << team->getName()
                  << " a terminat antrenamentul si elibereaza terenul.\n";
    }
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
        StadiumLock anfieldLock("Anfield");
        // StadiumLock copyLock = anfieldLock; // Eroare de compilare (Item 14: = delete)

        std::unique_ptr<FootballTeam> uniqueTeam = std::make_unique<FootballTeam>("Inter Milan", 1);
        uniqueTeam->setPlayer(0, "Lautaro");
        std::cout << "Unique ptr -> " << *uniqueTeam << "\n";

        std::shared_ptr<FootballTeam> sharedTeam1 = std::make_shared<FootballTeam>("AC Milan", 1);
        sharedTeam1->setPlayer(0, "Leao");
        std::shared_ptr<FootballTeam> sharedTeam2 = sharedTeam1;
        std::cout << "Shared ptr use_count: " << sharedTeam1.use_count() << " (" << *sharedTeam2 << ")\n";
    }

    // ==========================================================
    // ============ ADAUGARI LUCRAREA 7 (Move =, Polimorfism) ===
    // ==========================================================

    std::cout << "\n=== SCENARIUL 9: Move Assignment Operator & Operator << ===\n";
    FootballTeam barcelona("Barcelona", 2);
    barcelona.setPlayer(0, "Yamal");
    barcelona.setPlayer(1, "Pedri");

    FootballTeam bayern("Bayern", 1);
    bayern.setPlayer(0, "Kane");

    bayern = std::move(barcelona);
    std::cout << "Dupa Move Assignment:\n";
    std::cout << "  Sursa: " << barcelona << "\n";
    std::cout << "  Destinatie: " << bayern << "\n";

    std::cout << "\n=== SCENARIUL 10: Interfata, Mostenire si Polimorfism ===\n";
    std::vector<std::unique_ptr<ITeam>> tournamentTeams;
    tournamentTeams.push_back(std::make_unique<ClubTeam>("Manchester City", 2, "Premier League"));
    tournamentTeams.push_back(std::make_unique<NationalTeam>("Romania", 2, "UEFA"));

    for (const auto& team : tournamentTeams) {
        team->playMatch();
    }

    // ==========================================================
    // ============ ADAUGARI LUCRAREA 8 (Threads, Sem, RAII) ====
    // ==========================================================

    std::cout << "\n=== SCENARIUL 11: Fire de executie, Semafor RAII, Mutex RAII si Smart Pointers ===\n";
    {
        // Semafor care permite maxim 2 thread-uri simultan
        std::counting_semaphore<2> pitchSemaphore(2);
        std::mutex printMutex;

        // Pointer RAII partajat intre thread-uri
        auto sharedSquad = std::make_shared<FootballTeam>("Liverpool Academy", 2);
        sharedSquad->setPlayer(0, "Jucator A");
        sharedSquad->setPlayer(1, "Jucator B");

        std::vector<std::thread> threads;
        for (int i = 1; i <= 4; ++i) {
            threads.emplace_back(trainingSession, i, sharedSquad, std::ref(pitchSemaphore), std::ref(printMutex));
        }

        for (auto& t : threads) {
            t.join();
        }
    }

    std::cout << "\n=== SFARSIT (Se apeleaza destructorii) ===\n";
    return 0;
}