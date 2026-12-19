#pragma once
#include <filesystem>
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <optional>

// types, probably no behavior, just data 
struct counter {
    int chars;
    int lines;
    int files;
};

struct filepath_container {
    std::optional<std::vector<std::filesystem::path>> paths;
};

struct extensions_container {
    std::optional<std::vector<std::string>> extensions;
};


// functions
counter add_counts(counter a, counter b);

filepath_container find_files_starter(std::filesystem::path cur_dir, const extensions_container& ext, bool verbose, bool find_hidden);

std::vector<std::filesystem::path> find_files(std::filesystem::path cur_dir, const extensions_container& ext, bool any_extension, bool verbose, bool find_hidden);

counter execute_count(std::vector<std::filesystem::path> vec);

counter count_file(std::filesystem::path f);
