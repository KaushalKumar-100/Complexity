#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

bool collinear(pair<double,double> a,
               pair<double,double> b,
               pair<double,double> c) {
    return (b.first - a.first) * (c.second - a.second) ==
           (b.second - a.second) * (c.first - a.first);
}

int main() {
    int n;
    cout << "Enter number of points (>=100): ";
    cin >> n;

    if (n < 100) {
        cout << "n must be at least 100\n";
        return 0;
    }

    srand(time(0));
    vector<pair<double,double>> P;

    while (P.size() < n) {
        double x = -100.0 + (double)rand() / RAND_MAX * 200.0;
        double y = -100.0 + (double)rand() / RAND_MAX * 200.0;
        pair<double,double> newPoint = {x, y};

        bool valid = true;

        // Check collinearity with every pair
        for (int i = 0; i < P.size() && valid; i++) {
            for (int j = i + 1; j < P.size(); j++) {
                if (collinear(P[i], P[j], newPoint)) {
                    valid = false;
                    break;
                }
            }
        }

        if (valid) {
            P.push_back(newPoint);
        }
    }

    cout << "Generated " << n << " non-collinear points.\n";
    return 0;
}
