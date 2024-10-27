/*
KMPa.cpp
Wyszukiwanie wzorca za pomocą algorytmu Knutha-Morrisa-Pratta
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

// Implementacja algorytmu KMP
vector<int> computeLPSArray(const string& pattern) {
    int m = pattern.length();
    vector<int> lps(m, 0);
    int len = 0, i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

void KMPSearch(const string& pattern, const string& text) {
    int m = pattern.length();
    int n = text.length();
    vector<int> lps = computeLPSArray(pattern);

    int i = 0, j = 0, c = 0;
    while (i < n) {
        if (pattern[j] == text[i]) {
            i++;
            j++;
        }

        if (j == m) {
            c++;
            cout << "Znaleziono wzorzec na pozycji " << i - j << endl;
            j = lps[j - 1];
        } else if (i < n && pattern[j] != text[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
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
        cerr << "Poprawne użycie: KMP \"<wzorzec>\" <nazwa pliku>" << endl;
        return EXIT_FAILURE;
    }

    string pattern = removeQuotes(argv[1]);
    string filename = argv[2];
    string text = readFile(filename);

    KMPSearch(pattern, text);
    return EXIT_SUCCESS;
}
