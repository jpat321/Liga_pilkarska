#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>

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

int bilans(const Druzyna& d) {
    return d.bramkiZdobyte - d.bramkiStracone;
}

std::vector<std::vector<Mecz>> stworzTerminarz(int n) {
    std::vector<int> uklad;
    for (int i = 0; i < n; i++) {
        uklad.push_back(i);
    }
    std::shuffle(uklad.begin(), uklad.end(), generator);

    std::vector<std::vector<Mecz>> wszystkie;

    for (int k = 0; k < n - 1; k++) {
        std::vector<Mecz> kolejka;
        for (int i = 0; i < n / 2; i++) {
            int a = uklad[i];
            int b = uklad[n - 1 - i];
            Mecz m;
            if ((k + i) % 2 == 0) {
                m.gospodarz = a;
                m.gosc = b;
            } else {
                m.gospodarz = b;
                m.gosc = a;
            }
            kolejka.push_back(m);
        }
        wszystkie.push_back(kolejka);

        int ostatni = uklad[n - 1];
        for (int i = n - 1; i > 1; i--) {
            uklad[i] = uklad[i - 1];
        }
        uklad[1] = ostatni;
    }

    for (int k = 0; k < n - 1; k++) {
        std::vector<Mecz> kolejka;
        for (const auto& m : wszystkie[k]) {
            Mecz rewanz;
            rewanz.gospodarz = m.gosc;
            rewanz.gosc = m.gospodarz;
            kolejka.push_back(rewanz);
        }
        wszystkie.push_back(kolejka);
    }

    std::shuffle(wszystkie.begin(), wszystkie.end(), generator);
    for (auto& kolejka : wszystkie) {
        std::shuffle(kolejka.begin(), kolejka.end(), generator);
    }

    return wszystkie;
}

double szansaGospodarza(const Druzyna& gospodarz, const Druzyna& gosc) {
    double roznica = (gospodarz.elo + gospodarz.bonusUSiebie) - gosc.elo;
    return 1.0 / (1.0 + std::pow(10.0, -roznica / 400.0));
}

double losujForme(const Druzyna& d) {
    std::uniform_real_distribution<double> rozklad(1.0 - d.losowoscFormy, 1.0 + d.losowoscFormy);
    return rozklad(generator);
}

int losujGole(double srednia) {
    std::poisson_distribution<int> rozklad(srednia);
    int gole = rozklad(generator);
    if (gole > MAX_GOLI) {
        gole = MAX_GOLI;
    }
    return gole;
}

void zagrajMecz(Druzyna& gospodarz, Druzyna& gosc) {
    double szansa = szansaGospodarza(gospodarz, gosc);
    double sredniaGospodarza = SREDNIA_GOLI_W_MECZU * szansa * losujForme(gospodarz);
    double sredniaGoscia = SREDNIA_GOLI_W_MECZU * (1.0 - szansa) * losujForme(gosc);

    int goleG = losujGole(sredniaGospodarza);
    int goleA = losujGole(sredniaGoscia);

    gospodarz.rozegrane++;
    gosc.rozegrane++;

    gospodarz.bramkiZdobyte += goleG;
    gospodarz.bramkiStracone += goleA;
    gosc.bramkiZdobyte += goleA;
    gosc.bramkiStracone += goleG;

    if (goleG > goleA) {
        gospodarz.punkty += 3;
        gospodarz.zwyciestwa++;
        gosc.porazki++;
    } else if (goleG < goleA) {
        gosc.punkty += 3;
        gosc.zwyciestwa++;
        gospodarz.porazki++;
    } else {
        gospodarz.punkty += 1;
        gosc.punkty += 1;
        gospodarz.remisy++;
        gosc.remisy++;
    }

    if (POKAZUJ_MECZE) {
        std::cout << std::left << std::setw(22) << gospodarz.nazwa << " - "
                  << std::setw(22) << gosc.nazwa << " "
                  << goleG << " : " << goleA << "\n";
    }
}

bool czyWyzej(const Druzyna& a, const Druzyna& b) {
    if (a.punkty != b.punkty) {
        return a.punkty > b.punkty;
    }
    if (bilans(a) != bilans(b)) {
        return bilans(a) > bilans(b);
    }
    return a.bramkiZdobyte > b.bramkiZdobyte;
}

void wypiszTabele(const std::vector<Druzyna>& tabela, std::ostream& out) {
    out << std::left << std::setw(8) << "Miejsce" << std::setw(24) << "Druzyna"
        << std::right << std::setw(4) << "M" << std::setw(5) << "Pkt"
        << std::setw(10) << "Bramki" << std::setw(8) << "Bilans" << "\n";
    out << std::string(59, '-') << "\n";

    for (int i = 0; i < static_cast<int>(tabela.size()); i++) {
        const Druzyna& d = tabela[i];
        std::string bramki = std::to_string(d.bramkiZdobyte) + ":" + std::to_string(d.bramkiStracone);
        out << std::left << std::setw(8) << i + 1 << std::setw(24) << d.nazwa
            << std::right << std::setw(4) << d.rozegrane << std::setw(5) << d.punkty
            << std::setw(10) << bramki
            << std::showpos << std::setw(8) << bilans(d) << std::noshowpos << "\n";
    }
}

void sprawdzWyniki(const std::vector<Druzyna>& tabela, int liczbaKolejek) {
    int suma = 0;
    bool wszystkoOk = true;
    for (const auto& d : tabela) {
        suma += bilans(d);
        if (d.rozegrane != liczbaKolejek) {
            wszystkoOk = false;
        }
    }
    if (suma != 0) {
        wszystkoOk = false;
    }

    if (wszystkoOk) {
        std::cout << "Kontrola: kazda druzyna rozegrala " << liczbaKolejek
                  << " meczow, suma bilansow = 0 -> OK\n";
    } else {
        std::cout << "Kontrola: BLAD w wynikach!\n";
    }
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

    int n = static_cast<int>(druzyny.size());
    if (n < 2 || n % 2 != 0) {
        std::cerr << "Liczba druzyn musi byc parzysta (w pliku jest " << n << ").\n";
        return 1;
    }

    int liczbaKolejek = 2 * (n - 1);
    std::cout << "Liczba kolejek: " << liczbaKolejek << ", ziarno losowania: " << ziarno << "\n";

    std::vector<std::vector<Mecz>> terminarz = stworzTerminarz(n);

    for (int k = 0; k < liczbaKolejek; k++) {
        if (POKAZUJ_MECZE) {
            std::cout << "\n=== Kolejka " << k + 1 << " ===\n";
        }
        for (const auto& mecz : terminarz[k]) {
            zagrajMecz(druzyny[mecz.gospodarz], druzyny[mecz.gosc]);
        }
    }

    std::sort(druzyny.begin(), druzyny.end(), czyWyzej);

    std::cout << "\n=== TABELA KONCOWA ===\n";
    wypiszTabele(druzyny, std::cout);
    std::cout << "\n";
    sprawdzWyniki(druzyny, liczbaKolejek);

    std::ofstream plik("tabela.txt");
    if (plik.is_open()) {
        wypiszTabele(druzyny, plik);
        std::cout << "Tabela zapisana w pliku tabela.txt\n";
    } else {
        std::cout << "Nie udalo sie zapisac pliku tabela.txt\n";
    }

    return 0;
}
