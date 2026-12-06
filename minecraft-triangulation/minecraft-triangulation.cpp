// time(clear && g++ -o minecraft-triangulation.exe minecraft-triangulation.cpp) && ./minecraft-triangulation.exe < input.txt
// ./minecraft-triangulation.exe < input.txt
#include <iostream>
#include <cmath>
using namespace std;

int main(){
    double x1, z1, a1, x2, z2, a2, m1, m2, x, z;

    cout << "Type X, Z and angle (degrees) of first location." << endl;
    cin >> x1 >> z1 >> a1;
    cout << "Type X, Z and angle (degrees) of second location." << endl;
    cin >> x2 >> z2 >> a2;

    if(abs(a1 - a2) >= 90.0){
        cout << "Impossible" << endl;
        return 0;
    }

    a1 *= -1.0;
    a2 *= -1.0;
    m1 = tan(a1*M_PI/180.0);
    m2 = tan(a2*M_PI/180.0);
    z = (m1*z1 - m2*z2 + x2 - x1)/(m1 - m2);
    x = m1*(z - z1) + x1;

    cout << "X: " << x << "\nZ: " << z << endl;
}