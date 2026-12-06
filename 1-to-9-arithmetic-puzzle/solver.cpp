// time(clear && g++ -o solver.exe solver.cpp) && time ./solver.exe
// Puzzle: _ + _ - _      + 13 * _ / _      + 12 * _      + _ * _ / _ = 87
#include <bits/stdc++.h>
using namespace std;

int main(){
    auto now = chrono::system_clock::now();
    auto us = chrono::duration_cast<chrono::microseconds>(now.time_since_epoch()) % 1000000;
    time_t t = chrono::system_clock::to_time_t(now);
    tm tm_info = *localtime(&t);
    ostringstream oss;
    oss << put_time(&tm_info, "%Y%m%d%H%M%S");
    // oss << setw(6) << setfill('0') << us.count();
    ofstream valids("valids/" + oss.str() + ".txt");
    if(!valids){
        cerr << "Error opening valids text file." << endl;
        return 1;
    }

    double numbers[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    for(int i = 0; i < 962'880; ++i){
        next_permutation(numbers, numbers+9);

        if(numbers[0] + numbers[1] - numbers[2] + 13 * numbers[3] / numbers[4] + 12 * numbers[5] + numbers[6] * numbers[7] / numbers[8] == 87){
            valids << numbers[0];
            for(size_t i = 1; i < 9; ++i){
                valids << " " << numbers[i];
            }
            valids << "\n";
        }
    }

    return 0;
}