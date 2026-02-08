#include <iostream>
#include <vector>
#include <set>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    int n;
    cout << "Enter number of points: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid input\n";
        return 0;
    }

    srand(time(0));

    set<double> usedX, usedY;
    vector<pair<double, double>> P;

    while (P.size() < n) {
        double x = -100.0 + (double)rand() / RAND_MAX * 200.0;
        double y = -100.0 + (double)rand() / RAND_MAX * 200.0;

        // Check uniqueness
        if (usedX.count(x) == 0 && usedY.count(y) == 0) {
            usedX.insert(x);
            usedY.insert(y);
            P.push_back({x, y});
        }
    }

    // Display points
    cout << "\nGenerated Points:\n";
    for (auto &p : P) {
        cout << "(" << p.first << ", " << p.second << ")\n";
    }

    return 0;
}
