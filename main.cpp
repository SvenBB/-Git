#include <iostream>
#include <fstream>
#include <cmath>
#include <string>

using namespace std;

bool CheckValidInput() {
    if (cin.fail()) {
        cout << "Incorrect Input\n";
        return false;
    }
    return true;
}

bool CheckIfParamsAreValid(double a, double b, double h, int n) {
    if (h <= 0) {
        cout << "Step (h) is too small\n";
        return false;
    }
    if (a > b) {
        cout << "Start (a) is greater than End (b)\n";
        return false;
    }
    if (n < 1) {
        cout << "n must be at least 1\n";
        return false;
    }
    return true;
}

double Calculate(double x, int n) {
    double y = 0.0;
    if (x <= 0.0) {
        for (int i = 0; i <= n - 1; i++) {
            for (int j = 0; j <= n - 1; j++) {
                double denom = x - i + j;
                if (denom == 0.0) {
                    continue; // Пропускаем деление на ноль
                }
                y += 1.0 / denom;
            }
        }
    } else {
        y = 1.0;
        for (int i = 1; i <= n; i++) {
            y *= (1.0 / x - 1.0 / i);
        }
    }
    return y;
}

int main() {
    cout << "Enter Start (a), End (b), Step (h), n: ";
    double a, b, h;
    int n;
    cin >> a >> b >> h >> n;

    if (!CheckValidInput() || !CheckIfParamsAreValid(a, b, h, n)) {
        return 0;
    }

    string filename;
    cout << "Enter filename (e.g., results.txt): ";
    cin >> filename;

    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "Error: Could not open the file for writing.\n";
        return 0;
    }

    outFile << "\n------------------------------------------\n";
    outFile << " h | x | y\n";
    outFile << "------------------------------------------\n";

    for (double x = a; x <= b + 1e-9; x += h) {
        outFile << " " << h << " | " << x << " | " << Calculate(x, n) << "\n";
    }

    outFile << "------------------------------------------\n";
    outFile.close();

    cout << "Results successfully saved to " << filename << "\n";
    return 0;
}