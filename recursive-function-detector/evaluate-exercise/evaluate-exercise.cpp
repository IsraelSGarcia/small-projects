// time (clear && g++ -o evaluate-exercise/evaluate-exercise.exe evaluate-exercise/evaluate-exercise.cpp && ./evaluate-exercise/evaluate-exercise.exe 1 2025000001)
#include <bits/stdc++.h>
using namespace std;

bool code_completed = true;

int main(int argc, char** argv){
    string exercise_number = argv[1];
    string student_number = argv[2];

    string file_type;
    ifstream file("exercises/students/exercise-" + exercise_number + "/" + student_number + "/code.c");
    if(!file){
        file.clear();
        file.open("exercises/students/exercise-" + exercise_number + "/" + student_number + "/code.cpp");
        if(!file){
            cout << "Couldn't find student code file." << endl;
            return 1;
        }
        else{
            file_type = ".cpp";
        }
    }
    else{
        file_type = ".c";
    }

    if(!code_completed){
        system("bash -c \"g++ -o evaluate-code/evaluate-code.exe evaluate-code/evaluate-code.cpp > /dev/null 2>&1\"");
    }
    string command = "bash -c \"./evaluate-code/evaluate-code.exe exercises/expected/exercise-" + exercise_number + "/input.txt exercises/expected/exercise-" + exercise_number + "/output.txt exercises/students/exercise-" + exercise_number + "/" + student_number + "/code" + file_type + "\"";

    system(command.c_str());

    return 0;
}