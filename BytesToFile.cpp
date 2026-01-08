#include <iostream>
#include <fstream>
#include <string>
#include <cstddef>
#include "include/nlohmann/json.hpp"

using namespace nlohmann;
namespace fs = std::filesystem;



int main(){

    fs::path inPath = "./input";
    fs::path outPath = "./output";

    // check that directories exist
    fs::create_directory(inPath);
    fs::create_directory(outPath);

    auto dir_iterator = fs::directory_iterator("./input");
    size_t amount = std::distance(dir_iterator, fs::directory_iterator{});
    int i = 0;
    std::cout << "Found " << amount << " files\n";
    for(const auto &dir_entry : fs::directory_iterator("./input")){
        std::cout << dir_entry.path().filename().string()<< " " << ++i << "/" << amount << "\r";
        std::ifstream file(dir_entry.path());
        if(!file.is_open()){
            std::cout << "\ncould not open file!";
            return -1;
        }

        std::ofstream output("./output/"+dir_entry.path().filename().stem().string()+".wem", std::ios::binary);
        if(!output.is_open()){
            std::cout << "\ncould not open output file!";
            return -1;
        }

        try{
            json data = json::parse(file);
            auto &bytes = data["RawData"];
            for(auto &byte : bytes){
                output << byte.get<char>();
            }
            file.close();
            output.close();

        } catch (const json::parse_error& e){
            std::cout << "Error parsing json\n" << e.what() << std::endl;
            return 1;
        }

        
    }


    




    


    



    return 0;
}