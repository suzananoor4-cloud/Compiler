<<<<<<< HEAD
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

vector<string> keywords = {"int", "main", "cout", "endl", "return", "using", "namespace", "include"};

bool isKeyword(string s) {
    for (const string& key : keywords) {
        if (s == key) return true;
    }
    return false;
}

int main() {
    ifstream file("bin\\Debug\\input.txt");

    if (!file) {
        cout << "Error: input.txt not found!" << endl;
        return 1;
    }

    cout << "=== File Content ===\n";
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }

    file.clear();
    file.seekg(0);

    cout << "\n=== Tokens & Classification ===\n";
    char ch;
    string buffer;

    while (file.get(ch)) {
        string symbols = "(){};,<>=";
        if (symbols.find(ch) != string::npos) {
            if (!buffer.empty()) {
                if (isKeyword(buffer))
                    cout << buffer << " --> Keyword" << endl;
                else if (isdigit(buffer[0]))
                    cout << buffer << " --> Number" << endl;
                else
                    cout << buffer << " --> Identifier" << endl;
                buffer.clear();
            }
            cout << ch << " --> Symbol/Operator" << endl;
        }
        else if (isspace(ch)) {
            if (!buffer.empty()) {
                if (isKeyword(buffer))
                    cout << buffer << " --> Keyword" << endl;
                else if (isdigit(buffer[0]))
                    cout << buffer << " --> Number" << endl;
                else
                    cout << buffer << " --> Identifier" << endl;
                buffer.clear();
            }
        }
        else {
            buffer += ch;
        }
    }

    file.close();
    return 0;
}
=======
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <vector>
#include <algorithm>
using namespace std;


vector<string> keywords = {
    "int", "float", "double", "char", "string", "if", "else", "for", "while",
    "return", "void", "class", "public", "private", "protected", "include",
    "using", "namespace", "main", "switch", "case", "break", "continue"
};


bool isKeyword(const string& token) {
    return find(keywords.begin(), keywords.end(), token) != keywords.end();
}


bool isNumber(const string& token) {
    for (char c : token) {
        if (!isdigit(c)) return false;
    }
    return !token.empty();
}


bool isIdentifier(const string& token) {
    if (token.empty()) return false;
    if (!(isalpha(token[0]) || token[0] == '_')) return false;
    for (char c : token) {
        if (!(isalnum(c) || c == '_')) return false;
    }
    return true;
}


bool isSymbol(const string& token) {
    string symbols = ";{}()[]=+-*/<>,.";
    return token.size() == 1 && symbols.find(token[0]) != string::npos;
}

int main() {
    ifstream file("input.txt");
    if (!file) {
        cout << "Error: File not found!" << endl;
        return 1;
    }

    string line;

    cout << "=== File Content ===\n";
    while (getline(file, line)) {
        cout << line << endl;
    }


    file.clear();
    file.seekg(0, ios::beg);

    cout << "\n=== Tokens & Classification ===\n";
    while (getline(file, line)) {
        stringstream ss(line);
        string token;
        while (ss >> token) {
            if (isKeyword(token)) {
                cout << token << " --> Keyword\n";
//C:\Users\Suzana\Desktop\123\12345\input.txt           } else if (isNumber(token)) {
                cout << token << " --> Number\n";
            } else if (isIdentifier(token)) {
                cout << token << " --> Identifier\n";
            } else if (isSymbol(token)) {
                cout << token << " --> Symbol\n";
            } else {
                cout << token << " --> Unknown\n";
            }
        }
    }

    file.close();
    return 0;
}
>>>>>>> b7f01d6c2202c97f0e6d76b816305dadfbdcab1c
