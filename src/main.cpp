#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

struct Druzyna {
    std::string nazwa;
    double elo = 1500.0;
    double bonusUSiebie = 40.0;
    double losowoscFormy = 0.10;

    int rozegrane = 0;
    int zwyciestwa = 0;
    int remisy = 0;
    int porazki = 0;
    int bramkiZdobyte = 0;
    int bramkiStracone = 0;
    int punkty = 0;
};

struct Mecz {
    int gospodarz = 0;   
    int gosc = 0;
};


const int MAX_GOLI = 5;                    
const double SREDNIA_GOLI_W_MECZU = 2.7;   
const bool POKAZUJ_MECZE = true;           

std::mt19937 generator;                    

bool wczytajDruzyny(const std::string& sciezka, std::vector<Druzyna>& druzyny) {
    std::ifstream plik(sciezka);
    if (!plik.is_open()) {
        std::cerr << "Nie mozna otworzyc pliku: " << sciezka << "\n";
        return false;
    }

    druzyny.clear();
    std::string linia;
    bool naglowek = true;

    while (std::getline(plik, linia)) {
        if (linia.empty()) {
            continue;
        }

        if (naglowek) {
            naglowek = false;
            continue;
        }

        std::stringstream ss(linia);
        std::string nazwaStr, eloStr, bonusStr, losowoscStr;

        if (!std::getline(ss, nazwaStr, ';') ||
            !std::getline(ss, eloStr, ';') ||
            !std::getline(ss, bonusStr, ';') ||
            !std::getline(ss, losowoscStr, ';')) {
            std::cerr << "Zly format linii: " << linia << "\n";
            return false;
        }

        Druzyna d;
        d.nazwa = nazwaStr;
        d.elo = std::stod(eloStr);
        d.bonusUSiebie = std::stod(bonusStr);
        d.losowoscFormy = std::stod(losowoscStr);

        druzyny.push_back(d);
    }

    return !druzyny.empty();
}



int main(int argc, char* argv[]) {
    unsigned ziarno = static_cast<unsigned>(std::time(nullptr));
    if (argc > 1) {
        ziarno = static_cast<unsigned>(std::atoi(argv[1]));
    }
    generator.seed(ziarno);

    std::vector<Druzyna> druzyny;

    if (!wczytajDruzyny("dane/superlig_dane.csv", druzyny)) {
        std::cerr << "Wczytywanie nie powiodlo sie.\n";
        return 1;
    }

    std::cout << "Wczytano druzyn: " << druzyny.size() << "\n";
    for (const auto& d : druzyny) {
        std::cout << d.nazwa << " | ELO: " << d.elo << "\n";
    }


    return 0;
}
