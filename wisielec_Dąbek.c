#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Funkcja do rysowania wisielca 
void rysuj_wisielca(int bledy) {
    printf("\n--- RYSUNEK ---\n");
    if (bledy >= 1) {
        printf("  <--->\n");
        printf("  |   |\n");
    }
    if (bledy >= 2) {
        printf("  |   O\n");
    }
    if (bledy >= 3) {
        if (bledy == 3) printf("  |   |\n");
        if (bledy == 4) printf("  |  /|\n");
        if (bledy >= 5) printf("  |  /|\\\n");
    }
    if (bledy >= 6) {
        printf("  |  / \\\n");
    }
    printf("  |\n");
    printf("=========\n");
}

// Funkcja ktora pokazuje nam na ekranie ukryte s³owo (np. _ _ a _ _)
void wyswietl_slowo(char tablica[], int dlugosc) {
    printf("Slowo: ");
    // Petla for: zaczynamy od zera i idziemy do konca slowa
    // i++ oznacza, ze po kazdym kroku przesuwamy sie o jedna litere dalej
    for (int i = 0; i < dlugosc; i++) {
        // Wypisujemy jedna literke z tablicy
        // %c oznacza znak, a spacja po nim sprawia ze literki sie nie zlewaja
        printf("%c ", tablica[i]);
    }
    printf("\n");
}

//Funkcja która mówi nam czy gracz ju¿ odgad³ caloœæ czy jeszcze nie
// Zwraca 1, jeœli wszystko odgadniête, albo 0, jeœli wci¹¿ s¹ kreski
int sprawdz_czy_koniec(char tablica[], int dlugosc) {
    // Zaczynamy od i = 0 i idziemy a¿ do koñca d³ugoœci s³owa
    for (int i = 0; i < dlugosc; i++) {
        // Sprawdzamy, czy znak pod indeksem to dolna kreska
        if (tablica[i] == '_') {
            // Jeœli program znajdzie conajmniej jeden podkreœlnik, to znaczy, ¿e s³owo nie jest pe³ne
            return 0;
        }
    }
    return 1; // Brak kresek - wygrana
}

// Funkcja wczytujaca slowo losowo z pliku
void pobierz_slowo_z_pliku(char bufor[]) {
    // Próbujemy otworzyæ plik o nazwie "slowa.txt" w trybie odczytu ("r" - read)
    FILE* plik = fopen("slowa.txt", "r");
    // Sprawdzamy, czy plik w ogóle siê otworzy³
    if (plik == NULL) {
        printf("Brak pliku tekstowego - slowo testowe: test\n");
        // Jeœli pliku nie ma wpisujemy do gry s³owo awaryjne "test"
        strcpy(bufor, "test");
    }
    else {
        // Tworzymy tabelkê, która pomieœci s³owa wczytane z pliku (max 10 s³ów, ka¿de po max 50 liter)
        char baza_slow[10][50]; // Tablica max 10 s³ów
        int licznik = 0;

        // Wczytujemy wszystkie s³owa z pliku do tablicy az dojdziemy do koñca pliku (EOF)
        while (fscanf(plik, "%s", baza_slow[licznik]) != EOF) {
            licznik++; // Zwiêkszamy licznik, ¿eby wiedzieæ, ile s³ów ju¿ mamy
            // Zabezpieczenie przed przepe³nieniem tabelki
            if (licznik >= 100) break;
        }
        fclose(plik);

        // Losujemy jedno s³owo z tych, które wczytaliœmy
        if (licznik == 0) {
            strcpy(bufor, "test");
        }
        else {
            //bierzemy resztê z dzielenia losowej liczby przez iloœæ s³ów
            int indeks = rand() % licznik; // Losowy numer od 0 do licznik-1
            // Kopiujemy wylosowane s³owo z naszej tabelki do bufora gry
            strcpy(bufor, baza_slow[indeks]);
        }
    }
}

int main() {
    //Za ka¿dym razem, gdy gra siê w³¹czy, wylosuje siê inne s³owo dziêki time(NULL)
    srand(time(NULL));
    // DEKLARACJA ZMIENNYCH
    char slowo[50];        // Tablica na s³owo, które trzeba odgadn¹æ
    char zgadywane[50];    // Tablica w której trzymane s¹ kreski i okdryte litery
    char litera;           // Zmienna do przechowywania litery wpisanej przez gracza
    int bledy = 0;         // Licznik wpadek gracza
    int max_bledow = 6;    // Ustalony limit b³êdów
    int i;                 // Zmienna pomocnicza do pêtli
    int trafienie;         // Flaga: 1 jeœli litera jest w s³owie, 0 jeœli nie

    // Przygotowanie gry
    //Funkcja która wczyta losowe s³owo z pliku i zapisze je w "slowo"
    pobierz_slowo_z_pliku(slowo);
    // Sprawdzamy, ile liter ma wylosowane s³owo, ¿eby wiedzieæ, ile narysowaæ kresek
    int dlugosc = strlen(slowo);
    // Wype³niamy tablicê "zgadywane" samymi podkreœlnikami 
    for (i = 0; i < dlugosc; i++) {
        zgadywane[i] = '_';
    }
    // Bez tego komputer nie wiedzia³by gdzie koñczy siê s³owo
    zgadywane[dlugosc] = '\0';

    printf("GRA WISIELEC :)\n");

    // Petla glowna
    // Pêtla bêdzie siê powtarzaæ, dopóki liczba b³êdów jest mniejsza ni¿ limit (6)
    while (bledy < max_bledow) {
        // Najpierw pokazujemy  aktualny stan s³owa (np. _ _ a _ _)
        wyswietl_slowo(zgadywane, dlugosc);
        // Program wypisuje ile b³êdów ju¿ pope³niono
        printf("Bledy: %d/%d\n", bledy, max_bledow);
        // Podanie litery
        printf("Podaj litere: ");
        scanf(" %c", &litera);
        // Na pocz¹tku ka¿dego ruchu program zak³¹da ¿e gracz NIE TRAFI£ (trafienie = 0)
        trafienie = 0;
        // Przeszukujemy ca³e s³owo literka po literce
        for (i = 0; i < dlugosc; i++) {
            // Jeœli aktualna litera w s³owie pasuje do tej wpisanej przez gracza...
            if (slowo[i] == litera) {
                // ...to program wpisuje j¹ do tablicy "zgadywane" w to samo miejsce
                zgadywane[i] = litera;
                // program ustawia flagê trafienia na 1 
                trafienie = 1;
            }
        }
        // Po sprawdzeniu ca³ego s³owa program patrzy, co siê wydarzy³o:
        if (trafienie == 0) {
            // Jeœli trafienie zosta³o na zero, to znaczy, ¿e litery nie by³o w s³owie
            bledy = bledy + 1; // Zwiêkszamy licznik b³êdów o jeden

            printf("Nie ma takiej litery!\n");
        }
        else {
            // Jeœli trafienie zmieni³o siê na 1, to znaczy, ¿e gracz trafi³ chocia¿ raz
            printf("Brawo! Trafiles\n");
        }
        // Po kazdym ruchu wywolujemy funkcje, ktora rysuje odpowiedni etap wisielca
        // Przekazujemy jej aktualna liczbe bledow
        rysuj_wisielca(bledy);
        // program sprawdza, czy funkcja sprawdz_czy_koniec zwrocila 1 czyli brak kresek
        if (sprawdz_czy_koniec(zgadywane, dlugosc) == 1) {
            // Jesli tak program wyswietla komunikat o wygranej
            printf("\nWYGRALES! Slowo to: %s\n", slowo);
            return 0; // Koniec programu
        }
    }
    // Jesli program wyszedl z petli while, to znaczy, ze gracz przekroczyl limit bledow
    // Program wyswietla komunikat o pora¿ce i zdradza s³owo
    printf("\nPRZEGRALES! Slowo to: %s\n", slowo);

    return 0;
}