#include <bits/stdc++.h>
using namespace std;

string changeBaseToString(int number, int base){
    string newNumberReversed;
    while(number != 0){
        char temp = (char)(number % base);
        if(temp <= (char)9){
            temp += '0';
        }
        else{
            temp += 'A' - (char)10;
        }

        newNumberReversed += temp;
        number /= base;
    }
    
    string newNumber = newNumberReversed;
    const size_t n = newNumberReversed.length();
    for(size_t i = 0; i < n; ++i){
        newNumber[i] = newNumberReversed[n-i-1];
    }

    return newNumber;
}

vector<int> changeBaseToVector(int number, int base){
    vector<int> newNumberReversed;
    while(number != 0){
        newNumberReversed.push_back(number % base);
        number /= base;
    }
    
    vector<int> newNumber = newNumberReversed;
    const size_t n = newNumberReversed.size();
    for(size_t i = 0; i < n; ++i){
        newNumber[i] = newNumberReversed[n-i-1];
    }

    return newNumber;
}

int main(){
    int number;
    while(cin >> number){
        for(int i = 2; i <= 100; i++){
            vector<int> newNumber = changeBaseToVector(number, i);
            cout << i << ':';
            for(size_t i = 0; i < newNumber.size(); ++i){
                cout << ' ' << newNumber[i];
            }
            cout << endl;
        }
        cout << endl;
    }

    return 0;
}