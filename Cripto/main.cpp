#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

char table[5][5];
string cleanText(string input) {
    string from[] = { "ă", "Ă", "â", "Â", "î", "Î", "ș", "Ș", "ț", "Ț" };
    string to[] = { "A", "A", "A", "A", "I", "I", "S", "S", "T", "T" };

    for (int i = 0; i < 10; i++) {
        size_t pos = 0;
        while ((pos = input.find(from[i], pos)) != string::npos) {
            input.replace(pos, from[i].length(), to[i]);
            pos += to[i].length();
        }
    }

    string output = "";
    for (char c : input) {
        if (isalpha(c)) {
            char upper = toupper(c);
            if (upper == 'J') output += 'I';
            else output += upper;
        }
    }
    return output;
}

void generateTable(string key) {
    string processedKey = cleanText(key);
    string alphabet = "ABCDEFGHIKLMNOPQRSTUVWXYZ";
    string keyString = "";
    bool used[26] = { false };

    for (char c : processedKey) {
        if (c == 'J') c = 'I';
        if (!used[c - 'A']) {
            keyString += c;
            used[c - 'A'] = true;
        }
    }
    for (char c : alphabet) {
        if (!used[c - 'A']) {
            keyString += c;
            used[c - 'A'] = true;
        }
    }

    int k = 0;
    cout << "\nTabla Playfair Generata\n\n";
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            table[i][j] = keyString[k++];
            cout << table[i][j] << " ";
        }
        cout << endl;
    }
    cout << "\n";
}

vector<string> createDigraphs(string text) {
    text = cleanText(text);
    vector<string> digraphs;

    int i = 0;
    while (i < text.length()) {
        char first = text[i];
        if (i + 1 == text.length()) {
            char second = (first == 'X') ? 'Z' : 'X';
            string pair = ""; pair += first; pair += second;
            digraphs.push_back(pair);
            i++;
        }
        else {
            char second = text[i + 1];
            if (first == second) {
                second = (first == 'X') ? 'Z' : 'X';
                string pair = ""; pair += first; pair += second;
                digraphs.push_back(pair);
                i++;
            }
            else {
                string pair = ""; pair += first; pair += second;
                digraphs.push_back(pair);
                i += 2;
            }
        }
    }
    return digraphs;
}

void findPos(char c, int& row, int& col) {
    if (c == 'J') c = 'I';
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (table[i][j] == c) {
                row = i; col = j; return;
            }
        }
    }
}

string processText(string text, bool encryptMode) {
    vector<string> digraphs = createDigraphs(text);
    string result = "";
    int mod = encryptMode ? 1 : -1;
    cout << "\nDigrame utilizate: ";
    for (const string& d : digraphs) cout << d << " ";
    cout << "\n";
    for (string pair : digraphs) {
        int r1, c1, r2, c2;
        findPos(pair[0], r1, c1);
        findPos(pair[1], r2, c2);

        if (r1 == r2) {
            result += table[r1][(c1 + mod + 5) % 5];
            result += table[r2][(c2 + mod + 5) % 5];
        }
        else if (c1 == c2) {
            result += table[(r1 + mod + 5) % 5][c1];
            result += table[(r2 + mod + 5) % 5][c2];
        }
        else {
            result += table[r1][c2];
            result += table[r2][c1];
        }
    }
    return result;
}

int main() {
    string key, message;
    int choice;
    cout << "Cifrul Playfair\n";
    cout << "Introduceti cheia: ";
    getline(cin, key);
    generateTable(key);
    cout << "\nMeniu:\n1. Cripteaza\n2. Decripteaza\nAlege optiunea: ";
    cin >> choice;
    cin.ignore();
    cout << "Introduceti mesajul: ";
    getline(cin, message);
    if (choice == 1) {
        string encrypted = processText(message, true);
        cout << "\nMesaj Criptat: " << encrypted << endl;
    }
    else if (choice == 2) {
        string decrypted = processText(message, false);
        cout << "\nMesaj Decriptat: " << decrypted << endl;
    }
    else {
        cout << "Eroare.";
    }
    return 0;
}