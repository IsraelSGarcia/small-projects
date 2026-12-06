// Bash is a must-have for this entire project

// time (clear && g++ -o recursive-checker.exe recursive-checker.cpp && ./recursive-checker.exe 1 2025000001)
// ./recursive-checker 1 2025000001
#include <bits/stdc++.h>
using namespace std;

bool code_completed = true;

size_t function_find(const string& string_par, const string& substring, const size_t start_position){
    size_t position = string_par.find(substring, start_position);
    if(position == string::npos){
        return string::npos;
    }
    for(size_t i = position + substring.size(); i < string_par.size(); ++i){
        if(string_par[i] == '('){
            return position;
        }
        if(!isspace(static_cast<unsigned char>(string_par[i]))){
            return string::npos;
        }
    }
    return string::npos;
}

int main(int argc, char** argv){
    string exercise_number = argv[1];
    string student_number = argv[2];

    system("bash -c \"rm evaluate-exercise/evaluate-exercise.txt > /dev/null 2>&1\"");
    if(!code_completed){
        system("bash -c \"g++ -o evaluate-exercise/evaluate-exercise.exe evaluate-exercise/evaluate-exercise.cpp > /dev/null 2>&1\"");
    }
    string evaluate_exercise_command = "bash -c \"./evaluate-exercise/evaluate-exercise.exe " + exercise_number + " " + student_number + " > evaluate-exercise/evaluate-exercise.txt 2>&1\"";
    system(evaluate_exercise_command.c_str());

    cout << "Exercise " << exercise_number << ", student " << student_number << ":" << endl;
    
    ifstream file("evaluate-exercise/evaluate-exercise.txt");
    string file_string{istreambuf_iterator<char>(file), istreambuf_iterator<char>()};
    file.close();
    file.clear();
    if(file_string == "Valid by diff.\n"){
        string student_file_name = "exercises/students/exercise-" + exercise_number + "/" + student_number + "/code.c";
        file.open(student_file_name);
        if(!file){
            file.clear();
            student_file_name = "exercises/students/exercise-" + exercise_number + "/" + student_number + "/code.cpp";
            file.open(student_file_name);
            if(!file){
                cout << "Couldn't find file." << endl;
                return 1;
            }
        }

        file_string = string{istreambuf_iterator<char>(file), istreambuf_iterator<char>()};

        size_t open_comment_position;
        while((open_comment_position = file_string.find("//")) && open_comment_position != string::npos){
            file_string.erase(open_comment_position, file_string.find("\n", open_comment_position + 1) - open_comment_position);
        }

        while((open_comment_position = file_string.find("/*")) && open_comment_position != string::npos){
            file_string.erase(open_comment_position, file_string.find("*/", open_comment_position + 1) - open_comment_position + 2);
        }

        size_t open_parenthesis_position = file_string.find('(');
        while(open_parenthesis_position != string::npos){
            size_t function_position = string::npos;
            bool function_found = false;
            for(size_t j = open_parenthesis_position - 1; j >= 0;){
                if(!function_found && !isspace(static_cast<unsigned char>(file_string[j]))){
                    function_found = true;
                }
                if(function_found && isspace(static_cast<unsigned char>(file_string[j]))){
                    function_position = j+1;
                    break;
                }
                if(j > 0){
                    --j;
                }
                else{
                    function_position = j;
                    break;
                }
            }
            if(function_position == string::npos){
                open_parenthesis_position = file_string.find('(', open_parenthesis_position + 1);
                continue;
            }
            string function_name = file_string.substr(function_position, open_parenthesis_position - function_position);
            if(function_name == "if" || function_name == "while" || function_name == "for" || function_name == "switch" || function_name == "catch"){
                open_parenthesis_position = file_string.find('(', open_parenthesis_position + 1);
                continue;
            }

            stack<size_t> parentheses;
            parentheses.push(open_parenthesis_position);
            size_t close_parenthesis_position = string::npos;
            for(size_t i = open_parenthesis_position + 1; i < file_string.size(); ++i){
                if(file_string[i] == '('){
                    parentheses.push(i);
                }
                else if(file_string[i] == ')'){
                    parentheses.pop();
                    if(!parentheses.size()){
                        close_parenthesis_position = i;
                        break;
                    }
                }
            }
            if(close_parenthesis_position == string::npos){
                open_parenthesis_position = file_string.find('(', open_parenthesis_position + 1);
                continue;
            }

            size_t open_brace_position = file_string.find("{", close_parenthesis_position + 1);
            if(open_brace_position == string::npos){
                open_parenthesis_position = file_string.find('(', open_parenthesis_position + 1);
                continue;
            }

            stack<size_t> braces;
            braces.push(open_brace_position);
            size_t close_brace_position = string::npos;
            for(size_t i = open_brace_position + 1; i < file_string.size(); ++i){
                if(file_string[i] == '{'){
                    braces.push(i);
                }
                else if(file_string[i] == '}'){
                    braces.pop();
                    if(!braces.size()){
                        close_brace_position = i;
                        break;
                    }
                }
            }
            if(close_brace_position == string::npos){
                open_parenthesis_position = file_string.find('(', open_parenthesis_position + 1);
                continue;
            }


            if(function_find(file_string, function_name, open_brace_position + 1) < close_brace_position){
                cout << "Valid by recursive-checker." << endl;
                goto end;
            }
            
            open_parenthesis_position = file_string.find('(', open_parenthesis_position + 1);
        }
        cout << "Invalid by recursive-checker." << endl;
    }
    else{
        cout << file_string;
    }

end:
    system("bash -c \"rm evaluate-exercise/evaluate-exercise.txt > /dev/null 2>&1\"");
    return 0;
}