#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    int n;

    // 1. Ask user for number of points
    cout << "Enter number of points (positive integer): ";
    cin >> n;

    if (n <= 0) {
        cout << "Please enter a positive integer." << endl;
        return 0;
    }

    // Seed random number generator
    srand(time(0));

    vector<pair<double, double>> points;

    // 2. Generate random 2D points
    for (int i = 0; i < n; i++) {
        double x = -10.0 + static_cast<double>(rand()) / RAND_MAX * 20.0;
        double y = -10.0 + static_cast<double>(rand()) / RAND_MAX * 20.0;
        points.push_back({x, y});
    }

    // 3. Store points in a file
    ofstream file("points.txt");
    file << "# x y\n";
    for (auto &p : points) {
        file << p.first << " " << p.second << endl;
    }
    file.close();

    cout << "Points saved to points.txt" << endl;

    // 4. Plot points using gnuplot
    FILE *gnuplot = popen("gnuplot -persistent", "w");

    if (gnuplot) {
        fprintf(gnuplot, "set title 'Random 2D Points'\n");
        fprintf(gnuplot, "set xlabel 'X-axis'\n");
        fprintf(gnuplot, "set ylabel 'Y-axis'\n");
        fprintf(gnuplot, "set grid\n");
        fprintf(gnuplot, "plot 'points.txt' using 1:2 with points pointtype 7\n");
        fflush(gnuplot);
    } else {
        cout << "Error: gnuplot not found." << endl;
    }

    return 0;
}
