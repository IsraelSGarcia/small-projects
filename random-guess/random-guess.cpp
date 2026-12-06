// time (clear && g++ -o random-guess.exe random-guess.cpp) && ./random-guess.exe
#include <bits/stdc++.h>
using namespace std;

int main(){
    int count = 0;
    vector<int> answers(90);
    const int t = 10000;
    double single_number = 0;
    double multiple_numbers = 0;
    for(int i = 0; i < t; ++i){
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dist(1, 5);

        for(size_t j = 0; j < 90; ++j){
            answers[j] = dist(gen);
        }

        int single_answer = dist(gen);
        for(size_t j = 0; j < 90; ++j){
            if(single_answer == answers[j]){
                single_number += 1.0;
            }
        }

        for(size_t j = 0; j < 90; ++j){
            if(single_answer == dist(gen)){
                multiple_numbers += 1.0;
            }
        }

        cout << "i: " << i << "\n";
        cout << "single number:    " << single_number/(double)(i+1)/90.0 << "\n";
        cout << "multiple numbers: " << multiple_numbers/(double)(i+1)/90.0 << "\n";
        if(single_number > multiple_numbers){
            cout << 1 << "\n";
            ++count;
        }
        else{
            cout << 0 << "\n";
        }
        cout << "\n";
    }

    cout << "\n";
    cout << "single number:    " << single_number/(double)t/90.0 << "\n";
    cout << "multiple numbers: " << multiple_numbers/(double)t/90.0 << "\n";
    if(single_number > multiple_numbers){
        cout << 1 << "\n";
        ++count;
    }
    else{
        cout << 0 << "\n";
    }
    cout << "count: " << count << "\n";
    
    return 0;
}