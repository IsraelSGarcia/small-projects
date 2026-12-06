#include <bits/stdc++.h>
using namespace std;

// Works up to n = 1754 (1.98e+4930)
void longDoubleApproach(int n){
    const long double N = (long double)n;
    long double curr = 1.0l;
    long double pre = 1.0l;
    cout << "0: 1.00e+00" << endl;
    for(long double i = 1.0l; i < N; ++i){
        curr *= i;
        cout << fixed << setprecision(0) << i << ": ";
        cout << scientific << setprecision(2) << curr << endl;
    }
}

struct number{
    bool isNegative;
    basic_string<unsigned char> rep;

    number(int n){
        // Handle sign first, before modifying n
        isNegative = n < 0;
        if (n < 0) n = -n;  // Make n positive for processing
        
        // Handle zero case
        if (n == 0) {
            rep += (unsigned char)0;
            return;
        }
        
        // Build the number in base-256, big-endian format
        basic_string<unsigned char> temp;
        while(n != 0){
            temp += (unsigned char)(n % 256);
            n /= 256;
        }
        
        // Reverse to get big-endian representation
        rep.clear();
        for(int i = temp.length() - 1; i >= 0; --i){
            rep += temp[i];
        }
    }

    // Converts rep (base-256 big-endian) to decimal string
    string to_string() {
        if (rep.empty()) return "0";
        vector<unsigned char> bytes(rep.begin(), rep.end());
        vector<int> digits(1, 0); // Start with zero for correct initialization
        // Convert base-256 to decimal
        for (unsigned char byte : bytes) {
            int carry = byte;
            for (size_t i = 0; i < digits.size(); ++i) {
                int val = digits[i] * 256 + carry;
                digits[i] = val % 10;
                carry = val / 10;
            }
            while (carry) {
                digits.push_back(carry % 10);
                carry /= 10;
            }
        }
        // Remove leading zeros
        while (digits.size() > 1 && digits.back() == 0) digits.pop_back();
        string result;
        for (auto it = digits.rbegin(); it != digits.rend(); ++it)
            result += char('0' + *it);
        if (isNegative && result != "0") result = "-" + result;
        return result;
    }

    string to_scientific_string(int precision) {
        string dec = to_string();
        int len = dec.length();
        if (dec == "0") return "0";
        string result;
        result += dec[0];
        result += ".";
        if (len > 1) {
            if (len - 1 >= precision)
                result += dec.substr(1, precision);
            else {
                result += dec.substr(1);
                result.append(precision - (len - 1), '0');
            }
        } else {
            result.append(precision, '0');
        }
        result += "e+";
        if (len - 1 < 10) result += "0";
        result += std::to_string(len - 1);
        return result;
    }

    number operator+(const number& other) const {
        // Handle sign
        if (isNegative == other.isNegative) {
            // Addition of same sign numbers
            number result(0);
            result.isNegative = isNegative;
            const basic_string<unsigned char>& a = rep;
            const basic_string<unsigned char>& b = other.rep;
            int len_a = a.size(), len_b = b.size();
            int max_len = max(len_a, len_b);
            vector<unsigned char> sum(max_len + 1, 0);

            // Add from least significant byte (rightmost)
            for (int i = 0; i < max_len; ++i) {
                int va = (i < len_a) ? a[len_a - 1 - i] : 0;
                int vb = (i < len_b) ? b[len_b - 1 - i] : 0;
                int s = va + vb + sum[i];
                sum[i] = s % 256;
                sum[i + 1] = s / 256;
            }
            // Remove leading zeros
            int start = max_len;
            while (start > 0 && sum[start] == 0) --start;
            result.rep.clear();
            // Build big-endian rep
            for (int i = start; i >= 0; --i)
                result.rep += sum[i];
            return result;
        } else {
            // Different signs: reduce to subtraction
            // Determine which number is larger in absolute value
            const basic_string<unsigned char>& a = rep;
            const basic_string<unsigned char>& b = other.rep;
            
            // Compare absolute values
            bool a_larger = false;
            if (a.size() > b.size()) {
                a_larger = true;
            } else if (a.size() < b.size()) {
                a_larger = false;
            } else {
                // Same length, compare byte by byte
                for (size_t i = 0; i < a.size(); ++i) {
                    if (a[i] > b[i]) {
                        a_larger = true;
                        break;
                    } else if (a[i] < b[i]) {
                        a_larger = false;
                        break;
                    }
                }
            }
            
            number result(0);
            const basic_string<unsigned char>& larger = a_larger ? a : b;
            const basic_string<unsigned char>& smaller = a_larger ? b : a;
            
            int len_larger = larger.size(), len_smaller = smaller.size();
            vector<int> diff(len_larger, 0);
            
            // Subtract from least significant byte (rightmost)
            for (int i = 0; i < len_larger; ++i) {
                int vl = larger[len_larger - 1 - i];
                int vs = (i < len_smaller) ? smaller[len_smaller - 1 - i] : 0;
                diff[len_larger - 1 - i] = vl - vs;
            }
            
            // Handle borrowing
            for (int i = len_larger - 1; i > 0; --i) {
                if (diff[i] < 0) {
                    diff[i] += 256;
                    diff[i - 1] -= 1;
                }
            }
            
            // Remove leading zeros
            int start = 0;
            while (start < len_larger - 1 && diff[start] == 0) ++start;
            
            result.rep.clear();
            for (int i = start; i < len_larger; ++i)
                result.rep += (unsigned char)diff[i];
            
            // Result sign: same as the larger absolute value
            result.isNegative = a_larger ? isNegative : other.isNegative;
            
            return result;
        }
    }
    number operator*(const number& other) const {
        number result(0);
        result.isNegative = isNegative != other.isNegative;
        size_t len1 = rep.size(), len2 = other.rep.size();
        vector<unsigned int> temp(len1 + len2, 0);

        // Multiply from least significant byte (rightmost)
        for (int i = (int)len1 - 1; i >= 0; --i) {
            for (int j = (int)len2 - 1; j >= 0; --j) {
                temp[i + j + 1] += rep[i] * other.rep[j];
            }
        }
        // Handle carry
        for (int k = (int)temp.size() - 1; k > 0; --k) {
            temp[k - 1] += temp[k] / 256;
            temp[k] %= 256;
        }
        // Remove leading zeros
        size_t start = 0;
        while (start < temp.size() && temp[start] == 0) ++start;
        result.rep.clear();
        for (size_t i = start; i < temp.size(); ++i)
            result.rep += (unsigned char)temp[i];
        if (result.rep.empty()) result.rep += (unsigned char)0;
        return result;
    }
    }
;

// Seemingly works forever.
// Was run up to n = 118000 (1.83e+547238) that was represented by a rep of size 227236. Took 214m44.200s.
// The same number can be achieved in 18m57.610s with a smarter approach by only focousing on it.
void arbritarilyLargeNumberApproach(unsigned long long n){
    number factorial(1);
    for(unsigned long long i = 2; i <= n; ++i){
        factorial = factorial * number(i);
    }
    cout << n << ": " << factorial.to_scientific_string(2) << " size: " << factorial.rep.size() << endl;
}

int main(){
    // longDoubleApproach(1760);
    arbritarilyLargeNumberApproach(118000);
    return 0;
}