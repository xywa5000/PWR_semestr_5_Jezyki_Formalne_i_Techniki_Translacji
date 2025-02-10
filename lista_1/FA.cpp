/*
FA.cpp
Wyszukiwanie wzorca za pomocą automatów skończonych
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// Funkcja do wczytywania pliku
string readFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Nie można otworzyć pliku " << filename << endl;
        exit(EXIT_FAILURE);
    }
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    return content;
}

// Implementacja algorytmu wyszukiwania z wykorzystaniem automatu skończonego (FA)
vector<vector<int>> buildFiniteAutomaton(const string& pattern, int alphabetSize = 256) {
    int m = pattern.length();
    vector<vector<int>> automaton(m + 1, vector<int>(alphabetSize, 0));

    for (int state = 0; state <= m; ++state) {
        for (int x = 0; x < alphabetSize; ++x) {
            if (state < m && x == pattern[state]) {
                automaton[state][x] = state + 1;
            } else {
                automaton[state][x] = automaton[state > 0 ? automaton[state - 1][pattern[state - 1]] : 0][x];
            }
        }
    }
    return automaton;
}

void FASearch(const string& pattern, const string& text) {
    int m = pattern.length();
    int n = text.length();
    vector<vector<int>> automaton = buildFiniteAutomaton(pattern);

    int state = 0, c = 0;
    for (int i = 0; i < n; i++) {
        state = automaton[state][text[i]];
        if (state == m) {
            c++;
            cout << "Znaleziono wzorzec na pozycji " << i - m + 1 << endl;
        }
    }
    cout << "Znaleziono " << c << " wzorcow w pliku\n";
}

// Funkcja pomocnicza do usunięcia cudzysłowów z wzorca
string removeQuotes(const string& input) {
    if (input.front() == '"' && input.back() == '"') {
        return input.substr(1, input.size() - 2);
    }
    return input;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Poprawne użycie: FA \"<wzorzec>\" <nazwa pliku>" << endl;
        return EXIT_FAILURE;
    }

    string pattern = removeQuotes(argv[1]);
    string filename = argv[2];
    string text = readFile(filename);

    FASearch(pattern, text);
    return EXIT_SUCCESS;
}
