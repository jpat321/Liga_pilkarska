# Liga\_pilkarska



Projekt koncowy C++ dt. symulacji ligi piłkarskiej



Autorzy projektu i ich zadania:

Jakub Patoła | Stworzenie szkieletu projektu, przygotowanie i wczytanie danych ligi tureckiej Superlig, stworzenie repozytorium i odpowiednie przygotowanie gita pod kontrole jakości.

Filip Faleńczyk | Dodanie CMake do projektu, dodanie podstawowych narzędzi symulacji do ułatwienia pracy. Stworzenie terminarzu.

Piotr Zajchowski | Stworzenie symulacji meczu, sortowania i kontroli tabeli końcowej oraz zapisu wyników do pliku.



Celem projektu jest zasymulowanie pewnej ligi piłkarskiej (w tym przypadku ligi tureckiej Superlig) i jak się ona może potoczyć

Projekt używa własnego pliku z danymi o drużynach, gdzie ELO jest mniej więcej bazowane na obecnym ratingu drużyn Superlig ze strony ClubElo, co ma wpływ na większe szanse zwycięstwa drużyny z większym ELO

Terminarz:
Terminarz który generuje system meczu każdy z każdym tak aby symulować rozgrywki na własnym stadionie oraz na wyjeździe. Dla n drużyn program tworzy 2(n-1) kolejek po n/2 meczów właśnie po to żeby każdy grał ze sobą dwukrotnie. Algorytm nie uwzględnia powtórzeń drużyn i równomiernie rozkłada mecze w każdej kolejce, oraz mecze domowe i na wyjezdzie. Przy każdym uruchomieniu programu kolejność rozstawienia drużyn, układu kolejek oraz kolejności spotkań są losowo mieszanę. Przy tworzeniu tej funkcji posiłkowałem się ai aby jaknajwydatniej uwzględnić wszystkie te wymagania oraz aby logika tego miała sens.

Symulacja meczu:
Za rozgrywanie pojedynczych spotkań odpowiada zestaw funkcji opartych na rankingu ELO oraz elementach losowości. Najpierw program wylicza prawdopodobieństwo wygranej gospodarza na podstawie różnicy punktów ELO obu zespołów, doliczając bonus za grę na własnym stadionie. Następnie dla każdej drużyny losowana jest dyspozycja dnia (forma), która wpływa na oczekiwaną liczbę bramek w danym spotkaniu. Ostateczny wynik losowany jest z rozkładu Poissona z górnym limitem goli na drużynę, aby uniknąć nierealistycznych rezultatów. Po każdym meczu statystyki obu zespołów (rozegrane mecze, punkty, bilans bramkowy oraz zwycięstwa, remisy i porażki) są automatycznie aktualizowane, a wynik spotkania wypisywany jest w konsoli.

Tabela końcowa, kontrola i zapis wyników:
Po rozegraniu wszystkich kolejek drużyny są sortowane według standardowych zasad ligowych: w pierwszej kolejności decyduje liczba punktów, następnie bilans bramkowy, a przy dalszym remisie liczba bramek zdobytych. Gotowa tabela jest wypisywana w konsoli oraz automatycznie zapisywana do pliku `tabela.txt`. Dodatkowo program uruchamia funkcję kontrolną (`sprawdzWyniki`), która weryfikuje spójność symulacji. Sprawdza, czy każdy zespół rozegrał komplet spotkań oraz czy suma bilansów bramkowych wszystkich drużyn wynosi dokładnie 0.

Przebieg działania programu w kilku krokach

1. Program wczytuje dane drużyn z pliku dane/superlig_dane.csv oraz tworzy losowe ziarno do generatora.
2. Sprawdza poprawność liczby drużyn i generuje terminarz meczy
3. Rozgrywa mecze w kolejkach losując (z uwzględnieniem ELO) wynik końcowy meczu po czym aktualizuje te dane do tabeli końcowej 
4. Po zakończeniu meczy sortuje drużyny w tabeli, uruchamia kontrolę wyników oraz i w końcu wypisuje w konsoli tabelę końcowa ligi i eksportuje to jako plik do tabela.txt

*** INSTRUKCJA OBSŁUGI ***

Do uruchomienia programu wymagany jest kompilator C++ (W tym projekcie uruchomiono go z g++)

1. Po wczytaniu repo do pewnego katalogu należy do niego przejść w wierszu poleceń tak żeby było ...\Liga_pilkarska>
2. W wierszu poleceń wpisujemy komendę do kompilacji pliku, tj. g++ src\main.cpp -o main.exe (można opcjonalnie to zrobić przy pomocy CMakeLists.txt)
3. Po skompilowaniu programu w bieżącym katalogu głównym powstaje plik main.exe, który uruchamiamy z poziomu wiersza poleceń komendą .\main.exe
4. Uzyskany wynik wyświetla się w jako tabela w konsoli, a status końcowy ligi jest eksportowany do katalogu głównego jako plik tabela.txt

