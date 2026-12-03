#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <string>
#include <cstdlib>
#include <sstream>

void get_grid(std::string filename, std::vector<std::string> out){
    std::ifstream infile;

    infile.open(filename);

    if(!infile.is_open()){
        std::cout<<"error opening: "<<filename<<std::endl;
        std::exit(EXIT_FAILURE);
    }

    std::string tmp;

    while(infile>>tmp){
        out.push_back(tmp);
    }    
}

void get_words(std::string filename, std::vector<std::string> out){
    std::ifstream infile;

    infile.open(filename);

    if(!infile.is_open()){
        std::cout<<"error opening: "<<filename<<std::endl;
        std::exit(EXIT_FAILURE);
    }

    std::string tmp;

    while(infile>>tmp){
        out.push_back(tmp);
    }
}

std::string reverse_string (std::string in){
    std::string out;
    for (int i = in.size() -1; i >= 0; i--){
        out.push_back(in[i]);
    }
    return out;
}

int find_word (std::string line, std::string word){
    std::string rword = reverse_string(word);
    
    int wordpos = line.find(word);
    int rwordpos = line.find(rword);

    if(wordpos != -1){
        return wordpos;
    }
    if(rwordpos != -1){
        return rwordpos;
    }
    return -1;
}

std::vector<std::string> check_rows(const std::vector<std::string>& in, std::string word, bool& wordfound){
    wordfound = false;

    std::vector<std::string> empty = in;

    for (int j = 0; j < empty.size(); j++){
        for(int i = 0; i <empty[j].size(); i ++){
            empty[j][i] = '#';
        }
    }
    for(int j = 0; j<in.size(); j++){
        int index = find_word(in[j], word);

        if (index  >= 0){
                for (int i = index; i < index + word.size(); i++){
                    empty[j][i] = in[j][i];
                }
            wordfound = true;
        }
    }
    return empty;
}

std::vector<std::string> check_colums(const std::vector<std::string>& in, std::string word, bool& wordfound){
        wordfound = false;

    std::vector<std::string> empty = in;

    for (int j = 0; j < empty.size(); j++){
        for(int i = 0; i <empty[j].size(); i ++){
            empty[j][i] = '#';
        }
    }
    for(int j = 0; j<in[0].size(); j++){
        std::string line;
        for (int i = 0; i<in.size(); i++){
            line += in[i][j];
        }
        int index = find_word(line, word);

        if(index >= 0){
            for (int i = index; i < index + word.size(); i++){
                    empty[i][j] = in[i][j];
                }
            wordfound = true;
        }
    }
    return empty;
}

std::vector<std::string> update_grid(std::vector<std::string> currentgrid, std::vector<std::string> update){
    for (int i = 0; i < currentgrid.size(); i++){
        for (int j = 0; j< currentgrid[0].size(); j++){
            if(update[i][j] != '#'){
                currentgrid[i][j] = update[i][j];
            }
        }
    }
    return currentgrid;
}

// std::vector<std::string> find_all_words(const std::vector<std::string>& in, const std::vector<std::string>& words, std::vector<std::string>& wordsnotfound){
//     std::vector<std::string> currentgrid= in;
//     bool wordfound;

//     for (int j = 0; j < currentgrid.size(); j++){
//         for(int i = 0; i <currentgrid[j].size(); i ++){
//             currentgrid[j][i] = '#';
//         }
//     }
//     for (int i = 0; i<words.size(); i++){
//         currentgrid = update_grid(currentgrid, check_rows(in, words[i], wordfound));
//         if (!wordfound){
//             currentgrid = update_grid(currentgrid, check_colums(in, words[i], wordfound));
//         }
//         if(!wordfound){
//             wordsnotfound.push_back(words[i]);
//         }
//     }
//     return currentgrid;
// }

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    solution = grid;
    bool wordfound;

    for (int j = 0; j < solution.size(); j++){
        for(int i = 0; i <solution[j].size(); i ++){
            solution[j][i] = '#';
        }
    }
    for (int i = 0; i<words.size(); i++){
        solution = update_grid(solution, check_rows(grid, words[i], wordfound));
        if (!wordfound){
            solution = update_grid(solution, check_colums(grid, words[i], wordfound));
        }
        if(!wordfound){
            not_found.push_back(words[i]);
        }
    }
}



// void findwords(
//     const std::vector<std::string>& grid, 
//     const std::vector<std::string>& words,
//     std::vector<std::string>& solution,
//     std::vector<std::string>& not_found
// )

// int main(){
//     // std::vector<std::string> rows = {"olehaftifti",
//     //                                  "uyfvtawrerw",
//     //                                  "ollehhdesbh"};

//     // std::vector<std::string> cols = {"hrhewufrebv",
//     //                                  "eojfbvfnjni",
//     //                                  "lfrhuegberh",
//     //                                  "lfrjigbrhbv",
//     //                                  "ofhreubhbve"};
//     // std::string a = "hello";

//     // std::string b = "ahello";

//     // bool wordfound;

//     // // std::cout<< find_word(b, a, rev)<<" "<< rev;
//     // std::string out;
//     // std::vector<std::string> v = check_rows(rows, a, wordfound);

//     // std::vector<std::string> w = check_colums(cols, a, wordfound);

//     std::vector<std::string> current = {"#b#",
//                                         "#a#",
//                                         "#t#"};

//     std::vector<std::string> upd = {"###",
//                                     "bat",
//                                     "###"};

//     std::vector<std::string> x = update_grid(current, upd);

//     for(int i = 0; i < x.size(); i++){
//         std::cout<<x[i]<<std::endl;
//     } 
//     // std::cout<<wordfound;
// }

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}