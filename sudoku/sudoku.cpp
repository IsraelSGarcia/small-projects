#include <bits/stdc++.h>
using namespace std;

struct point{
    size_t x, y;
};

point makePoint(size_t x, size_t y){
    point newPoint;
    newPoint.x = x;
    newPoint.y = y;
    return newPoint;
}

vector<vector<char>> readSimple(){
    string line;
    getline(cin, line);

    const size_t n = (line.length()+1)/2;
    vector<vector<char>> grid(n, vector<char>(n));

    for(size_t i = 0; i < n; ++i){
        grid[0][i] = line[2*i];
    }

    for(size_t i = 1; i < n; ++i){
        for(size_t j = 0; j < n; ++j){
            cin >> grid[i][j];
        }
    }
    
    return grid;
}

vector<vector<char>> readGrid(){
    vector<vector<char>> grid(1);

    // first line
    string line;
    getline(cin, line);
    for(size_t i = 0; i < line.size(); ++i){
        if(line[i] != ' ' && line[i] != '|'){
            grid[0].push_back(line[i]);
        }
    }

    // other lines
    for(size_t j = 1; j < grid[0].size(); ++j){
        grid.push_back(vector<char>());
        string line;
        while(getline(cin, line) && line[0] == '-'){}
        for(size_t i = 0; i < line.size(); ++i){
            if(line[i] != ' ' && line[i] != '|'){
                grid[j].push_back(line[i]);
            }
        }
    }

    return grid;
}

void printSimple(vector<vector<char>>& grid){
    const size_t n = grid.size();
    for(size_t i = 0; i < n; ++i){
        cout << grid[i][0];
        for(size_t j = 1; j < n; ++j){
            cout << ' ' << grid[i][j];
        }
        cout << '\n';
    }
}

void printGrid(vector<vector<char>>& grid){
    const size_t n = grid.size();
    const size_t m = (size_t)sqrt(n);
    cout << grid[0][0];
    for(size_t j = 1; j < n; ++j){
        if(j % m == 0){
            cout << " |";
        }
        cout << ' ' << grid[0][j];
    }
    cout << '\n';
    const size_t mMinusOne = m - 1;
    for(size_t i = 1; i < n; ++i){
        if(i % m == 0){
            for(size_t j = 0; j < m; ++j){
                cout << "--";
            }
            for(size_t j = 1; j < mMinusOne; ++j){
                cout << "+-";
                for(size_t k = 0; k < m; ++k){
                    cout << "--";
                }
            }
            cout << '+';
            for(size_t j = 0; j < m; ++j){
                cout << "--";
            }
            cout << '\n';
        }
        cout << grid[i][0];
        for(size_t j = 1; j < n; ++j){
            if(j % m == 0){
                cout << " |";
            }
            cout << ' ' << grid[i][j];
        }
        cout << '\n';
    }
}

void immediatePrint(vector<vector<char>>& grid){
    system("clear");
    printGrid(grid);
}

void solve(vector<vector<char>>& grid){
    int counter = 0;
    const size_t n = grid.size();
    const size_t m = (size_t)sqrt(n);
    stack<point> pointsStack;

    bool backTrack = false;
    char lastChar;
    size_t i = 0;
    while(i < n){
        size_t j = 0;
        while(j < n){
            if(grid[i][j] != '.'){
                ++j;
                continue;
            }

            char temp;
            if(backTrack){
                backTrack = false;
                temp = ++lastChar;
                grid[i][j] = '.';
            }
            else{
                temp = '1';
            }
            
            bool valid = false;
            while(!valid && temp <= '9'){
                valid = true;
                for(size_t k = 0; k < n; ++k){
                    if(grid[i][k] == temp){
                        valid = false;
                        break;
                    }
                }
                if(!valid){
                    if(!valid && temp <= '9'){
                        ++temp;
                    }
                    continue;
                }
                for(size_t k = 0; k < n; ++k){
                    if(grid[k][j] == temp){
                        valid = false;
                        break;
                    }
                }
                if(!valid){
                    if(!valid && temp <= '9'){
                        ++temp;
                    }
                    continue;
                }
                size_t startI = (i/m)*m;
                size_t startJ = (j/m)*m;
                for(size_t k = startI; k < startI + m; ++k){
                    for(size_t l = startJ; l < startJ + m; ++l){
                        if(grid[k][l] == temp){
                            valid = false;
                            break;
                        }
                    }
                    if(!valid){
                        break;
                    }
                }
                if(!valid && temp <= '9'){
                    ++temp;
                }
            }
            if(valid){
                grid[i][j] = temp;
                pointsStack.push(makePoint(i, j));

                // immediatePrint(grid);
            }
            else{
                if(pointsStack.empty()){
                    cout << "The input is not solvable." << endl;
                    return;
                }

                point previous = pointsStack.top();
                pointsStack.pop();

                i = previous.x;
                j = previous.y;
                backTrack = true;

                lastChar = grid[i][j];
                grid[i][j] = '.';
            }

            if(!backTrack){
                ++j;
            }
        }

        if(!backTrack){
            ++i;
        }
    }
}

void solve2(vector<vector<char>>& grid){
    const size_t n = grid.size();
    const size_t m = (size_t)sqrt(n);

    vector<vector<vector<bool>>> poss(n, vector<vector<bool>>(n, vector<bool>(n, false)));
    // initialize matrix of possibilites
    for(size_t i = 0; i < n; ++i){
        for(size_t j = 0; j < n; ++j){
            if(grid[i][j] != '.'){
                // for the same row
                for(size_t k = 0; k < n; ++k){
                    poss[i][k][grid[i][j]] = true;
                }
                // for the same column
                for(size_t k = 0; k < n; ++k){
                    poss[k][j][grid[i][j]] = true;
                }
                // for the same square
                size_t startI = (i/m)*m;
                size_t startJ = (j/m)*m;
                for(size_t k = startI; k < startI + m; ++k){
                    for(size_t l = startJ; l < startJ + m; ++l){
                        poss[k][l][grid[i][j]] = true;
                    }
                }
            }
        }
    }

    auto cmp = [](size_t a, size_t b){
        return a > b;
    };
    priority_queue<size_t, vector<size_t>, decltype(cmp)> prioridade(cmp);
}

int main(){
    vector<vector<char>> grid = readGrid();
    solve(grid);
    printGrid(grid);
    return 0;
}