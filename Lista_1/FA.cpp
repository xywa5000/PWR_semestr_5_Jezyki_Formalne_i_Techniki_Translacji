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

// Funkcja do tworzenia automatu skonczonego na podstawie wzorca
std::vector<std::vector<int>> buildFiniteAutomaton(const std::string& pattern) {
    int m = pattern.length();
    std::vector<std::vector<int>> automaton(256, std::vector<int>(m, 0));

    automaton[pattern[0]][0] = 1;
    int x = 0;
    for (int state = 1; state <= m; state++) {
        for (int ch = 0; ch < 256; ch++) {
            automaton[ch][state] = automaton[ch][x];
        }
        if (state < m) {
            automaton[pattern[state]][state] = state + 1;
            x = automaton[pattern[state]][x];
        }
    }

    return automaton;
}

// Funkcja do wyszukiwania wzorca w tekscie przy uzyciu automatu skonczonego
int searchPatternInText(const std::string& pattern, const std::string& text) {
    int n = text.length();
    int m = pattern.length();
    int k = 0;
    std::vector<std::vector<int>> automaton = buildFiniteAutomaton(pattern);
    
    int state = 0;
    for (int i = 0; i < n; i++) {
        state = automaton[text[i]][state];
        if (state == m) {
            std::cout << "Znaleziono wzorzec na pozycji " << (i - m + 1) << std::endl;
            k++;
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
