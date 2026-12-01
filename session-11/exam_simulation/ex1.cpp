#include <iostream>
#include <string>
#include <fstream>
using namespace std;

const int n = 100;
const int alphabet_size = 26;

string parseString(string s);
string *loadText(int &size);
void print(string *original_strings, int size);
void computeMetrics(string *original_strings, int size);
void computeFrequency(string *original_strings, int size);
bool checkStringXAnagram(string a, string b);
void identifyAnagram(string *original_strings, int size);


int main() {
    int size;
    string *original_strings = loadText(size);
    print(original_strings, size);

    computeMetrics(original_strings, size);

    computeFrequency(original_strings, size);

    identifyAnagram(original_strings, size);

    delete[] original_strings;
    
    return 0;
}

string parseString(string s) {
    string t;
    for(int i = 0; i < s.size(); i++) {
        if(s[i] != ',' && s[i] != '.' && s[i] != ';' && s[i] != ':' && s[i] != '?' && s[i] != '!') {
            t += s[i];
        }
    }
    return t;
}

string *loadText(int &size) {
    fstream in("strings-input.txt");

    string *original_strings = new string[n];
    size = 0;
    string tmp;
    if(in.is_open()) {
        while(in >> tmp) {
            tmp = parseString(tmp);
            original_strings[size] = tmp;
            size++;
        }
    }

    return original_strings;
}

void print(string *original_strings, int size) {
    cout << "Content of the array: ";
    for(int i = 0; i < size-1; i++) {
        cout << original_strings[i] << ", ";
    }
    cout << original_strings[size-1] << "\n";
}

void computeMetrics(string *original_strings, int size) {
    int vowels = 0, consonants = 0, digits = 0, special = 0;
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < original_strings[i].size(); j++) {
            char current = original_strings[i][j];

            if((current >= 'a' && current <= 'z') || (current >= 'A' && current <= 'Z')) {
                if(current == 'A' || current == 'E' || current == 'I' || current == 'O' || current == 'U' || current == 'a' || current == 'e' || current == 'i' || current == 'o' || current == 'u') {
                    vowels++;
                } else {
                    consonants++;
                }
            } else if(current >= '0' && current <= '9') {
                digits++;
            } else {
                special++;
            }
        }
    }

    cout << "METRICS:\n";
    cout << "- Number of vowels: " << vowels << "\n";
    cout << "- Number of consonants: " << consonants << "\n";
    cout << "- Number of digits: " << digits << "\n";
    cout << "- Number of special characters: " << special << "\n";
}

void computeFrequency(string *original_strings, int size) {
    int occ[alphabet_size] = {};
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < original_strings[i].size(); j++) {
            char current = original_strings[i][j];
            if(current >= 'A' && current <= 'Z') {
                current = current - 'A' + 'a';
            }
            if(current >= 'a' && current <= 'z') {
                occ[current-'a']++;
            }
        }
    }
    cout << "FREQUENCY:\n";
    for(int i = 0; i < alphabet_size; i++) {
        if(occ[i] > 0) {
            cout << "-" << (char)(i+'a') << ": " << occ[i] << "\n";
        }
    }
}

bool checkStringXAnagram(string a, string b) {
    int occA[alphabet_size] = {};
    int occB[alphabet_size] = {};

    for(int i = 0; i < a.size(); i++) {
        char current = a[i];
        if(current >= 'A' && current <= 'Z') {
            current = current - 'A' + 'a';
        }
        if(current >= 'a' && current <= 'z') {
            occA[current-'a']++;
        }
    }

    for(int i = 0; i < b.size(); i++) {
        char current = b[i];
        if(current >= 'A' && current <= 'Z') {
            current = current - 'A' + 'a';
        }
        if(current >= 'a' && current <= 'z') {
            occB[current-'a']++;
        }
    }

    bool ans = true;
    for(int i = 0; i < alphabet_size; i++) {
        if(occA[i] != occB[i]) {
            ans = false;
        }
    }

    return ans;
}

void identifyAnagram(string *original_strings, int size) {
    cout << "ANAGRAMS:\n";
    for(int i = 0; i < size; i++) {
        // fissiamo original_strings[i] come primo elemento
        for(int j = 0; j < size; j++) {
            // fissiamo original_strings[j] come secondo elemento
            if(i != j) {
                if(checkStringXAnagram(original_strings[i], original_strings[j])) {
                    cout << "- " <<  original_strings[i] << " & " << original_strings[j] << "\n";
                }
            }
        }
    }
}
