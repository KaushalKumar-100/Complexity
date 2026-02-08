#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>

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
    vector<pair<double,double>> P;

    double minX = numeric_limits<double>::max();
    double maxX = numeric_limits<double>::lowest();
    double minY = numeric_limits<double>::max();
    double maxY = numeric_limits<double>::lowest();

    // Generate points
    for (int i = 0; i < n; i++) {
        double x = -10.0 + (double)rand() / RAND_MAX * 20.0;
        double y = -10.0 + (double)rand() / RAND_MAX * 20.0;
        P.push_back({x, y});

        minX = min(minX, x);
        maxX = max(maxX, x);
        minY = min(minY, y);
        maxY = max(maxY, y);
    }

    // Save points
    ofstream pf("points.txt");
    for (auto &p : P)
        pf << p.first << " " << p.second << endl;
    pf.close();

    // Triangle T
    pair<double,double> A = P[0];               // vertex from P
    pair<double,double> B = {maxX + 3, minY - 2};
    pair<double,double> C = {minX - 2, maxY + 3};

    // Save triangle
    ofstream tf("triangle.txt");
    tf << A.first << " " << A.second << endl;
    tf << B.first << " " << B.second << endl;
    tf << C.first << " " << C.second << endl;
    tf << A.first << " " << A.second << endl;   // close triangle
    tf.close();

    // Plot using gnuplot
    FILE *gp = popen("gnuplot -persistent", "w");
    if (gp) {
        fprintf(gp, "set title 'Points P and Enclosing Triangle T'\n");
        fprintf(gp, "set xlabel 'X'\n");
        fprintf(gp, "set ylabel 'Y'\n");
        fprintf(gp, "set grid\n");
        fprintf(gp, "plot 'points.txt' with points pointtype 7 title 'P', \
                            'triangle.txt' with lines lw 2 title 'T'\n");
        fflush(gp);
    }

    return 0;
}
