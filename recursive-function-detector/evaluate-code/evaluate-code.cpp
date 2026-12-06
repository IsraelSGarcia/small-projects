// time (clear && g++ -o evaluate-code/evaluate-code.exe evaluate-code/evaluate-code.cpp && ./evaluate-code/evaluate-code.exe "exercises copy/expected-exercises/exercise-1_expected/exercise-1_input.txt" "exercises copy/expected-exercises/exercise-1_expected/exercise-1_output.txt" "exercises copy/students-exercises/exercise-1/exercise-1_2025000001/exercise-1_2025000001.c")
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv){
    string input = argv[1];
    string correct_output = argv[2];
    string code_file_name = argv[3];

    input = "\\\"" + input + "\\\"";
    correct_output = "\\\"" + correct_output + "\\\"";
    code_file_name = "\\\"" + code_file_name + "\\\"";

    string code_file_simple_name;
    size_t code_file_simple_name_size;
    size_t code_file_simple_name_position = 0;
    string file_type;
    bool isThereADot = false;
    for(size_t i = 0; i < code_file_name.size(); ++i){
        if(code_file_name[i] == '/' && code_file_name.size() > i + 1){
            code_file_simple_name_position = i + 1;
        }
        if(code_file_name[i] == '.'){
            code_file_simple_name_size = i - code_file_simple_name_position;
            if(code_file_name.size() > i + 3 && code_file_name.substr(i+1, 3) == "cpp"){
                file_type = "cpp";
            }
            else if(code_file_name.size() > i + 1 && code_file_name.substr(i+1, 1) == "c"){
                file_type = "c";
            }
            else{
                cout << "Incompatible file type." << endl;
                return(1);
            }
            isThereADot = true;
        }
    }
    if(!isThereADot){
        cout << "Missing file type." << endl;
        return(1);
    }
    string directory_name = code_file_name.substr(0, code_file_simple_name_position);
    code_file_simple_name = code_file_name.substr(code_file_simple_name_position, code_file_simple_name_size);
    string compiler;
    if(file_type == "c"){
        compiler = "gcc";
    }
    else{
        compiler = "g++";
    }

    string executable_name = directory_name + code_file_simple_name + ".exe\\\"";
    string compilation_output_name = directory_name + "compilation-output.txt\\\"";
    string run_output_name = directory_name + "run-output.txt\\\"";
    string diff_output_name = directory_name + "diff-output.txt\\\"";

    string delete_command = "bash -c \"rm " + executable_name + " > /dev/null 2>&1 && rm " + compilation_output_name + " > /dev/null 2>&1 && rm " + run_output_name + " > /dev/null 2>&1 && rm " + diff_output_name + " > /dev/null 2>&1\"";
    system(delete_command.c_str());

    string compile_command = "bash -c \""+ compiler + " -o " + executable_name + " " + code_file_name + " > " + compilation_output_name + " 2>&1\"";
    system(compile_command.c_str());

    string run_command = "bash -c \"./" + executable_name + " < " + input + " > " + run_output_name + " 2>&1\"";
    system(run_command.c_str());

    string diff_command = "bash -c \"diff " + correct_output + " " + run_output_name + " > " + diff_output_name + " 2>&1\"";
    system(diff_command.c_str());

    string diff_output_name_unquoted = diff_output_name;
    diff_output_name_unquoted.erase(diff_output_name_unquoted.size()-2, 2);
    diff_output_name_unquoted.erase(0, 2);
    ifstream file(diff_output_name_unquoted);
    if(!file){
        cout << "Error opening " << diff_output_name_unquoted << "." << endl;
        return 1;
    }
    string file_string((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    if(file_string.size()){
        cout << "Invalid by diff." << endl;
    }
    else{
        cout << "Valid by diff." << endl;
    }

    system(delete_command.c_str());
    return 0;
}