#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;

// All the main work is done here (not in main)
void analyzeSourceCode(ifstream &input, ofstream &output) {
    string line;
    int totalLines = 0;
    int nonEmptyLines = 0;
    int emptyLines = 0;
    int totalChars = 0;

    output << "========== SOURCE CODE ANALYSIS ==========" << endl;

    // Read the file line by line until the end (EOF)
    while (getline(input, line)) {

        // If the file came from Windows, a '\r' may remain at the end. Remove it.
        if (!line.empty() && line[line.length() - 1] == '\r') {
            line.erase(line.length() - 1);
        }

        totalLines++;
        output << "Line " << totalLines << ": " << line << endl;

        // Count characters (spaces and tabs are included, newline is not)
        totalChars += line.length();

        // Check if the line has at least one non-whitespace character
        bool hasText = false;
        for (int i = 0; i < line.length(); i++) {
            if (!isspace((unsigned char)line[i])) {
                hasText = true;
                break;
            }
        }

        if (hasText) {
            nonEmptyLines++;
        } else {
            emptyLines++;
        }
    }

    output << "========== STATISTICS ==========" << endl;
    output << "Total lines      : " << totalLines << endl;
    output << "Non-empty lines  : " << nonEmptyLines << endl;
    output << "Empty lines      : " << emptyLines << endl;
    output << "Total characters : " << totalChars << endl;
}

// main() only does setup: open files, check, call function, close files
int main() {
    ifstream input("input.txt");
    ofstream output("output.txt");

    if (!input.is_open()) {
        cout << "Error: Could not open input.txt. Please check that the file exists." << endl;
        return 1;
    }
    if (!output.is_open()) {
        cout << "Error: Could not create output.txt." << endl;
        input.close();
        return 1;
    }

    analyzeSourceCode(input, output);

    input.close();
    output.close();

    cout << "Analysis complete. Check output.txt" << endl;
    return 0;
}