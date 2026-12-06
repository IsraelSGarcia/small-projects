// time(clear && g++ -o calculator.exe calculator.cpp) && ./calculator.exe
#include <bits/stdc++.h>
using namespace std;

struct symbol{
    size_t id = 0;
    bool isNumber = false;
    string nan = "";
    long double number = 0.0L;
    char trig = 'n';
};

void printOne(list<symbol>& symbols, list<symbol>::iterator it){
    if(it->isNumber){
        cout << it->number;
    }
    else{
        cout << it->nan;
    }
    cout << "\tid: " << it->id << "\tisNum: " << it->isNumber << " nan: " << it->nan << " num: " << it->number << " trig: " << it->trig << endl;
}

void printAll(list<symbol>& symbols){
    cout << "Print All:" << endl;
    for(list<symbol>::iterator it = symbols.begin(); it != symbols.end(); ++it){
        printOne(symbols, it);
    }
    cout << endl;
};

#define pall printAll(symbols)
#define pone printOne(symbols, it)

void evaluate(list<symbol>& symbols,list<symbol>::iterator start, list<symbol>::iterator end){
    // Other functions
    for(list<symbol>::iterator it = next(start); it != end && it != symbols.end(); ++it){
        if(it->isNumber) continue;
        it->isNumber = true;
        if(it->nan == "^"){
            it->number = pow(prev(it)->number, next(it)->number);
            symbols.erase(prev(it));
            symbols.erase(next(it));
        }
        else if(it->nan == "!"){
            it->number = 1.0L;
            for(double i = 2.0L; i <= prev(it)->number; i+=1.0L){
                it->number *= i;
            }
            symbols.erase(prev(it));
        }
        else if(it->nan == "exp"){
            it->number = pow(M_E, next(it)->number);
            symbols.erase(next(it));
        }
        else if(it->nan == "%"){
            it->number = prev(it)->number/100.0L;
            symbols.erase(prev(it));
            if(next(it)->isNumber){
                it->number *= next(it)->number;
                symbols.erase(next(it));
            }
        }
        else if(it->nan == "log" || it->nan == "log10"){
            it->number = log10(next(it)->number);
            symbols.erase(next(it));
        }
        else if(it->nan == "log2"){
            it->number = log2(next(it)->number);
            symbols.erase(next(it));
        }
        else if(it->nan.size() > 3 && it->nan.substr(0, 3) == "log"){
            it->number = log2(next(it)->number)/log2(stod(it->nan.substr(3)));
            symbols.erase(next(it));
        }
        else if(it->nan == "ln"){
            it->number = log(next(it)->number);
            symbols.erase(next(it));
        }
        else if(it->nan == "sin"){
            if(next(it)->trig == 'd'){
                it->trig = 'd';
                it->number = sin(next(it)->number * M_PI / 180.0L);
            }
            else{
                it->trig = 'r';
                it->number = sin(next(it)->number);
            }
            symbols.erase(next(it));
        }
        else if(it->nan == "cos"){
            if(next(it)->trig == 'd'){
                it->trig = 'd';
                it->number = cos(next(it)->number * M_PI / 180.0L);
            }
            else{
                it->trig = 'r';
                it->number = cos(next(it)->number);
            }
            symbols.erase(next(it));
        }
        else if(it->nan == "tan"){
            if(next(it)->trig == 'd'){
                it->trig = 'd';
                it->number = tan(next(it)->number * M_PI / 180.0L);
            }
            else{
                it->trig = 'r';
                it->number = tan(next(it)->number);
            }
            symbols.erase(next(it));
        }
        else if(it->nan == "arcsin"){
            it->number = asin(next(it)->number);
            it->trig = 'r';
            if(next(it)->trig == 'd'){
                it->trig = 'd';
                it->number *= 180 / M_PI;
            }
            symbols.erase(next(it));
        }
        else if(it->nan == "arccos"){
            it->number = acos(next(it)->number);
            it->trig = 'r';
            if(next(it)->trig == 'd'){
                it->trig = 'd';
                it->number *= 180 / M_PI;
            }
            symbols.erase(next(it));
        }
        else if(it->nan == "arctan"){
            it->number = atan(next(it)->number);
            it->trig = 'r';
            if(next(it)->trig == 'd'){
                it->trig = 'd';
                it->number *= 180 / M_PI;
            }
            symbols.erase(next(it));
        }
        else if(it->nan == "deg"){
            it->number = next(it)->number;
            if(next(it)->trig != 'd'){
                it->number *= 180.0L / M_PI;
            }
            it->trig = 'd';
            symbols.erase(next(it));
        }
        else if(it->nan == "rad"){
            it->number = next(it)->number;
            if(next(it)->trig == 'd'){
                it->number *= M_PI / 180.0L;
            }
            it->trig = 'r';
            symbols.erase(next(it));
        }
        else if(it->nan == "sqrt"){
            it->number = sqrt(next(it)->number);
            symbols.erase(next(it));
        }
        
        else{
            it->isNumber = false;
        }
    }

    // Multiplication and division
    for(list<symbol>::iterator it = next(start); it != end; ++it){
        if(!it->isNumber && (it->nan == "*" || it->nan == "/")){
            it->isNumber = true;
            if(it->nan == "*"){
                it->number = prev(it)->number * next(it)->number;
            }
            else{
                it->number = prev(it)->number / next(it)->number;
            }
            symbols.erase(prev(it));
            symbols.erase(next(it));
        }
    }

    // Adition and subtraction
    for(list<symbol>::iterator it = next(start); it != end; ++it){
        if(!it->isNumber && (it->nan == "+" || it->nan == "-")){
            it->isNumber = true;
            if(it == next(start) || !prev(it)->isNumber){
                it->number = next(it)->number;
                if(it->nan == "-"){
                    it->number *= -1;
                }
            }
            else{
                if(it->nan == "+"){
                    it->number = prev(it)->number + next(it)->number;
                }
                else{
                    it->number = prev(it)->number - next(it)->number;
                }
                symbols.erase(prev(it));
            }
            symbols.erase(next(it));
        }
    }
}

void calculator(){
    string line;
    while(getline(cin, line)){
        // Empty line
        if(!line.size()){
            cout << endl;
            continue;
        }

        // Removing spaces
        for(size_t i = 0; i < line.size();){
            if(line[i] == ' '){
                line.erase(i, 1);
            }
            else{
                ++i;
            }
        }

        // Tokenization
        list<symbol> symbols;
        size_t counter = 1;
        for(size_t i = 0; i < line.size(); ++i){
            symbol newSymbol;
            newSymbol.id = counter++;
            if((line[i] >= '0' && line[i] <= '9') || line[i] == '.'){
                size_t numEnd = line.size()-1;
                for(size_t j = i+1; j < line.size(); ++j){
                    if((line[j] < '0' || line[j] > '9') && line[j] != '.'){
                        numEnd = j-1;
                        break;
                    }
                }

                newSymbol.isNumber = true;
                newSymbol.number = stod(line.substr(i, numEnd-i+1));
                
                i = numEnd;
            }
            else if(line[i] >= 'a' && line[i] <= 'z'){
                size_t nanEnd = line.size()-1;
                for(size_t j = i+1; j < line.size(); ++j){
                    if(line[j] < 'a' || line[j] > 'z'){
                        nanEnd = j-1;
                        break;
                    }
                }

                newSymbol.isNumber = false;
                newSymbol.nan = line.substr(i, nanEnd-i+1);
                if(newSymbol.nan == "log"){
                    for(size_t j = nanEnd+1; j < line.size(); ++j){
                        if(line[j] == '('){
                            nanEnd = j-1;
                            newSymbol.nan = line.substr(i, nanEnd-i+1);
                            break;
                        }
                    }
                }
                else if(newSymbol.nan == "e"){
                    newSymbol.isNumber = true;
                    newSymbol.number = M_E;
                }
                else if(newSymbol.nan == "pi"){
                    newSymbol.isNumber = true;
                    newSymbol.number = M_PI;
                }
                else if(newSymbol.nan == "deg"){
                    symbols.back().trig = 'd';
                    if(line.size() < i+3 || line[i+3] != '('){
                        symbols.back().trig = 'd';
                        i = nanEnd;
                        continue;
                    }
                }
                else if(newSymbol.nan == "rad"){
                    symbols.back().trig = 'r';
                    if(line.size() < i+3 || line[i+3] != '('){
                        symbols.back().trig = 'r';
                        i = nanEnd;
                        continue;
                    }
                }

                i = nanEnd;
            }
            else{
                newSymbol.isNumber = false;
                newSymbol.nan = line[i];
            }
            symbols.push_back(newSymbol);
        }
        if(true){
            symbol firstSymbol;
            firstSymbol.id = 0;
            firstSymbol.isNumber = false;
            firstSymbol.nan = "(";
            symbols.push_front(firstSymbol);

            symbol lastSymbol;
            lastSymbol.id = symbols.size();
            lastSymbol.isNumber = false;
            lastSymbol.nan = ")";
            symbols.push_back(lastSymbol);
        }

        // Parentheses
        vector<pair<list<symbol>::iterator,list<symbol>::iterator>> parentheses;
        stack<list<symbol>::iterator> pStack;
        for(list<symbol>::iterator it = symbols.begin(); it != symbols.end(); ++it){
            if(!it->isNumber){
                if(it->nan == "("){
                    pStack.push(it);
                }
                else if(it->nan == ")"){
                    parentheses.push_back({pStack.top(), it});
                    pStack.pop();
                }
            }
        }
        sort(parentheses.begin(), parentheses.end(), [](auto& a, auto& b){
            return (a.second->id - a.first->id) < (b.second->id - b.first->id);
        });
        for(auto it = parentheses.begin(); it != parentheses.end(); it++){
            evaluate(symbols, it->first, it->second);
            symbols.erase(it->first);
            symbols.erase(it->second);
        }

        // Finishing
        if(symbols.size() != 1){
            cout << "Erro. Sobraram " << symbols.size() << " simbolos:" << endl;
            printAll(symbols);
            continue;
        }
        if(true){
            stringstream result;
            result << defaultfloat << setprecision(numeric_limits<long double>::digits10 -3) << symbols.begin()->number;
            string resultString = result.str();
            size_t findIndex;
            if((findIndex = resultString.find("e-")) && (findIndex != string::npos)){
                result.str("");
                result << fixed << setprecision(numeric_limits<long double>::digits10 -3) << symbols.begin()->number;
                resultString = result.str();
                size_t erasePosition = resultString.size();
                for(size_t i = resultString.size()-1;;){
                    if(resultString[i] == '.'){
                        erasePosition = i;
                        break;
                    }
                    else if(resultString[i] != '0'){
                        erasePosition = i+1;
                        break;
                    }
                    
                    if(i) --i; else break;
                }
                if(erasePosition < resultString.size()){
                    resultString.erase(erasePosition);
                }
            }
            else if((findIndex = resultString.find("e+")) && (findIndex != string::npos)){
                string exponent = resultString.substr(findIndex+2);
                resultString.erase(findIndex);
                resultString += " * 10^" + exponent;
            }
            cout << resultString;
            if(symbols.begin()->nan == "arcsin" || symbols.begin()->nan == "arccos" || symbols.begin()->nan == "arctan" || symbols.begin()->nan == "deg" || symbols.begin()->nan == "rad"){
                if(symbols.begin()->trig == 'd'){
                    cout << " deg";
                }
                else{
                    cout << " rad";
                }
            }
            cout << endl << endl;
        }
    }
}

int main(){
    calculator();
    return 0;
}