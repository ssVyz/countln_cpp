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
    // just kidding, this one will probably have behavior
    std::optional<std::vector<std::string>> extensions;
};


// functions
counter add_counts(counter a, counter b);

std::vector<std::filesystem::path> find_files(std::filesystem::path cur_dir, const xtensions_container& ext, bool verbose, bool find_hidden);

counter execute_count(std::vector<std::filesystem::path> vec);

counter count_file(std::filesystem::path f);
