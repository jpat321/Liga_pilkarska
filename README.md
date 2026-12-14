# Liga\_pilkarska



Projekt koncowy C++ dt. symulacji ligi piłkarskiej



Autorzy projektu i ich zadania:

Jakub Patoła | Stworzenie szkieletu projektu, przygotowanie i wczytanie danych ligi tureckiej Superlig, stworzenie repozytorium i odpowiednie przygotowanie gita pod kontrole jakości.

Filip Faleńczyk | Dodanie CMake do projektu, dodanie podstawowych narzędzi symulacji do ułatwienia pracy. Stworzenie terminarzu.

Piotr Zajchowski | Stworzenie symulacji meczu i aktualizacji statystyk drużyn.



Celem projektu jest zasymulowanie pewnej ligi piłkarskiej (w tym przypadku ligi tureckiej Superlig) i jak się ona może potoczyć

Projekt używa własnego pliku z danymi o drużynach, gdzie ELO jest mniej więcej bazowane na obecnym ratingu drużyn Superlig ze strony ClubElo, co ma wpływ na większe szanse zwycięstwa drużyny z większym ELO

Terminarz:
Terminarz który generuje system meczu każdy z każdym tak aby symulować rozgrywki na własnym stadionie oraz na wyjeździe. Dla n drużyn program tworzy 2(n-1) kolejek po n/2 meczów właśnie po to żeby każdy grał ze sobą dwukrotnie. Algorytm nie uwzględnia powtórzeń drużyn i równomiernie rozkłada mecze w każdej kolejce, oraz mecze domowe i na wyjezdzie. Przy każdym uruchomieniu programu kolejność rozstawienia drużyn, układu kolejek oraz kolejności spotkań są losowo mieszanę. Przy tworzeniu tej funkcji posiłkowałem się ai aby jaknajwydatniej uwzględnić wszystkie te wymagania oraz aby logika tego miała sens.

Symulacja meczu:
Za rozgrywanie pojedynczych spotkań odpowiada zestaw funkcji opartych na rankingu ELO oraz elementach losowości. Najpierw program wylicza prawdopodobieństwo wygranej gospodarza na podstawie różnicy punktów ELO obu zespołów, doliczając bonus za grę na własnym stadionie. Następnie dla każdej drużyny losowana jest dyspozycja dnia (forma), która wpływa na oczekiwaną liczbę bramek w danym spotkaniu. Ostateczny wynik losowany jest z rozkładu Poissona z górnym limitem goli na drużynę, aby uniknąć nierealistycznych rezultatów. Po każdym meczu statystyki obu zespołów (rozegrane mecze, punkty, bilans bramkowy oraz zwycięstwa, remisy i porażki) są automatycznie aktualizowane, a wynik spotkania wypisywany jest w konsoli.






