#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

struct Point {
    int x;
    long long y;
};

long long convert_to_decimal(const string& s, int base) {
    long long num = 0;
    for (size_t i = 0; i < s.length(); ++i) {
        char c = s[i];
        int val;
        if (isdigit(c))
            val = c - '0';
        else if (isalpha(c))
            val = toupper(c) - 'A' + 10;
        else
            continue;
        num = num * base + val;
    }
    return num;
}

// Return y value of polynomial at x=0 (constant term), using Lagrange interpolation
long long compute_Lagrange_constant(const vector<Point>& points, int k) {
    double C = 0;
    for (int i = 0; i < k; ++i) {
        double t = points[i].y;
        for (int j = 0; j < k; ++j)
            if (i != j)
                t *= (0.0 - points[j].x) * 1.0 / (points[i].x - points[j].x);
        C += t;
    }
    return (long long)(C + 0.5); // Round to nearest integer
}

int string_to_int(const string& s) {
    int x = 0; std::stringstream ss(s); ss >> x;
    return x;
}

int main() {
    string line;
    int n = 0, k = 0;
    vector<Point> points;
    while (getline(cin, line)) {
        line.erase(remove_if(line.begin(), line.end(), ::isspace), line.end());
        if (line.find("\"n\":") != string::npos) {
            int pos = line.find(":") + 1;
            n = string_to_int(line.substr(pos));
        }
        if (line.find("\"k\":") != string::npos) {
            int pos = line.find(":") + 1;
            k = string_to_int(line.substr(pos));
        }
        if (line.find("\"base\":") != string::npos) {
            int start = line.find(":\"") + 2;
            int end = line.find("\"", start);
            int base = string_to_int(line.substr(start, end - start));
            getline(cin, line); // next line: "value"
            line.erase(remove_if(line.begin(), line.end(), ::isspace), line.end());
            int vstart = line.find(":\"") + 2;
            int vend = line.find("\"", vstart);
            string valstr = line.substr(vstart, vend - vstart);

            Point p;
            p.x = (int)points.size() + 1; // Use order as x-value for this test case
            p.y = convert_to_decimal(valstr, base);
            points.push_back(p);
        }
    }

    // Use only first k points as required
    vector<Point> use_points;
    for (int i = 0; i < k && i < (int)points.size(); ++i)
        use_points.push_back(points[i]);

    long long C = compute_Lagrange_constant(use_points, k);

    cout << "Value of constant term C is: " << C << endl;
    return 0;
}
