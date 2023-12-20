/*
Krzysztof Dobrucki
268507
Informatyka Algorytmiczna
Semestr 5
Jezyki Formalne i Techniki Translacji
Laboratorium
Lista 1
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

// Funkcja do tworzenia tablicy najdluzszych wspolnych prefiksow i sufiksow (LPS)
std::vector<int> computeLPS(const std::string& pattern) {
    int m = pattern.length();
    std::vector<int> lps(m, 0);
    int len = 0;  // Długosc aktualnie analizowanego prefikso-sufiksu

    for (int i = 1; i < m; i++) {
        while (len > 0 && pattern[i] != pattern[len]) {
            len = lps[len - 1];
        }
        if (pattern[i] == pattern[len]) {
            len++;
        }
        lps[i] = len;
    }

    return lps;
}

// Funkcja do wyszukiwania wzorca w tekscie przy użyciu algorytmu Knutha-Morrisa-Pratta (KMP)
int searchPatternInText(const std::string& pattern, const std::string& text) {
    int n = text.length();
    int m = pattern.length();
    int k = 0; // Licznik wystapien
    std::vector<int> lps = computeLPS(pattern);

    int i = 0;  // Indeks w tekscie
    int j = 0;  // Indeks w wzorcu

    while (i < n) {
        if (pattern[j] == text[i]) {
            i++;
            j++;
        }

        if (j == m) {
            std::cout << "Znaleziono wzorzec na pozycji " << (i - j) << std::endl;
            k++;
            j = lps[j - 1];
        } else if (i < n && pattern[j] != text[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    return k;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Sposób użycia: " << argv[0] << " <szukany wzorzec> <nazwa pliku do przeszukania>" << std::endl;
        return 1;
    }

    std::string pattern = argv[1];
    std::string filename = argv[2];

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Nie udało się otworzyć pliku: " << filename << std::endl;
        return 1;
    }

    std::string text((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();

    int n = searchPatternInText(pattern, text);
    std::cout << "Liczba wystapien w pliku: " << n;

    return 0;
}
