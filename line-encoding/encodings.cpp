
#include <iostream>
#include <vector>
#include <string>
using namespace std;

void drawGraph(string title, vector<int> levels,
               string data, int halves) {

    cout << "\n\n" << title << "\n";

    int width = 5;
    int total = levels.size();

    // Print binary input
    cout << "Bits: ";
    for (char bit : data)
        cout << bit << "    ";
    cout << "\n";

    // Print waveform
    for (int i = 0; i < total; i++) {

        if (levels[i] == 1)
            cout << "-------";
        else if (levels[i] == -1)
            cout << "       ";
        else
            cout << "       ";
    }

    cout << "\n";

    for (int i = 0; i < total; i++) {

        if (levels[i] == 1)
            cout << "   +V  ";
        else if (levels[i] == -1)
            cout << "   -V  ";
        else
            cout << "   0   ";
    }

    cout << "\n";

    for (int i = 0; i < total; i++) {
        if (levels[i] == -1)
            cout << "-------";
        else
            cout << "       ";
    }

    cout << "\n";
}

int main() {

    string data;
    cout << "Enter binary data: ";
    cin >> data;

    vector<int> unipolar, polar, nrzi, ami;
    vector<int> manchester, diffManchester;

    int level = -1;
    int last = -1;
    int previous = 1;

    for (char bit : data) {

        unipolar.push_back(bit == '1' ? 1 : 0);
        polar.push_back(bit == '1' ? 1 : -1);

        if (bit == '1')
            level = -level;
        nrzi.push_back(level);

        if (bit == '1') {
            last = -last;
            ami.push_back(last);
        }
        else {
            ami.push_back(0);
        }

        if (bit == '1') {
            manchester.push_back(-1);
            manchester.push_back(1);
        }
        else {
            manchester.push_back(1);
            manchester.push_back(-1);
        }

        if (bit == '0')
            previous = -previous;

        diffManchester.push_back(previous);

        previous = -previous;
        diffManchester.push_back(previous);
    }

    drawGraph("Unipolar NRZ", unipolar, data, 1);
    drawGraph("Polar NRZ", polar, data, 1);
    drawGraph("NRZ-I", nrzi, data, 1);
    drawGraph("Bipolar AMI", ami, data, 1);
    drawGraph("Manchester", manchester, data, 2);
    drawGraph("Differential Manchester",
              diffManchester, data, 2);

    return 0;
}
