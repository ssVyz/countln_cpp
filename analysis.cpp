
#include "analysis.hpp"


/// struct helper functions ///
// counter addition helper
counter add_counts(counter a, counter b) {
    counter new_count = counter{};
    new_count.chars = a.chars + b.chars;
    new_count.lines = a.lines + b.lines;
    new_count.files = a.files + b.files;
    return new_count;
}

// check if paths are empty, helper
bool has_paths(filepath_container c) {
    if (c.paths == std::nullopt) return false;
    return true;
}

// check if extensions are empty, helper
bool has_extensions(extensions_container c) {
    if (c.extensions == std::nullopt) return false;
    return true;
}

// check if extension exists in an extension vector, helper
bool extension_exists(std::vector<std::string>& exts, std::string query) {
    bool res = false;
    for (const std::string& item : exts) {
        if (item == query) res = true;
        break;
    }
    return res;
}

// helper function that figures out if a path is a hidden folder, i.e. first letter is a "."
bool is_hidden(const std::filesystem::path& item) {
    std::string path_str = item.string();
    int path_len = path_str.length();
    for (int i = path_len - 1; i >= 0; i--) {
        if (path_str[i] == '/' || path_str[i] == '\\') {
            if (path_str[i+1] == '.') return true;
        }
    }
    return false;
}


/// RECURSIVE FUNCTION entry point
///////////////////////////////
filepath_container find_files_starter(const std::filesystem::path& cur_dir, extensions_container& ext, bool verbose, bool find_hidden) {
    // Use result_vec for easier processing in the loops. return product will be the result_container, can be returned early as nullopt
    filepath_container result_container{std::nullopt};
    std::vector<std::filesystem::path> result_vec;
    if (!std::filesystem::exists(cur_dir)) return result_container;
    // Does the extensions container have any extensions? If yes, make a working copy of the extensions
    bool any_extension = !has_extensions(ext);
    std::vector<std::string> exts;
    if (!any_extension) {
        exts = ext.extensions.value();
    }
    /// recursive function call
    result_vec = find_files(cur_dir, exts, any_extension, verbose, find_hidden);
    // check return and return a container
    if (result_vec.empty()) return result_container;
    result_container.paths = result_vec;
    return result_container;
}


/// FILEFINDER RECURSIVE FUNCTION
////////////////////////////////
std::vector<std::filesystem::path> find_files(const std::filesystem::path& cur_dir, std::vector<std::string>& exts, bool any_extension, bool verbose, bool find_hidden) {
    //// Main loop for finding files
    /// Walks all folders and adds found files to the filepath list
    std::vector<std::filesystem::path> result_vec{};
    for (const auto& item : std::filesystem::directory_iterator(cur_dir)) {
        // case its a folder
        if (std::filesystem::is_directory(item)) {
            // hidden folder branch
            if (is_hidden(item.path()) && !find_hidden) {
                if (verbose) {std::cout << "Hidden folder detected, skipping: " << item.path() << "\n";}
                continue;
            }
            //if (item.path().string().find(".git") == std::string::npos) {continue;}
            // go to directory
            if (verbose) {std::cout << "Going to directory: " << item.path() << "\n";}
            std::vector<std::filesystem::path> new_vec = find_files(item, exts, any_extension, verbose, find_hidden);
            result_vec.insert(result_vec.end(), new_vec.begin(), new_vec.end());
        }
        // case its a file
        if (std::filesystem::is_regular_file(item)) {
            // std::cout << "Comparing: " << item.path().extension() << " with " << file_ext << "\n";
            std::string file_ext = "UNINITIALIZED";
            if (!any_extension) {
                file_ext = exts[0]; // PRELIMINARY
            }
            if (any_extension || item.path().extension() == file_ext) {
                result_vec.push_back(item.path());
                if (verbose) {std::cout << "Found file: " << item.path() << " CORRECT type!\n";}
            } else {
                if (verbose) {std::cout << "Found file: " << item.path() << " not right type, ignore!\n";}
            }
        }
    }
    return result_vec;
}

// this walks the found files vector
counter execute_count(std::vector<std::filesystem::path> vec) {
    counter main_count{0, 0, 0};
    for (std::filesystem::path file : vec) {
        counter new_count = add_counts(main_count, count_file(file));
        main_count = new_count;
    }
    return main_count;
}

// this processes a single file
counter count_file(std::filesystem::path f) {
    counter file_count{0, 0, 0};
    std::ifstream file(f);
    if (!file.is_open()) {
        std::cerr << "could not open file: " << f.string();
        return file_count;
    }

    int char_counter = 0;
    char c;
    while (file.get(c)) {
        char_counter++;
    }
    file_count.chars = char_counter;

    // reset stream 
    file.clear();
    file.seekg(0, std::ios::beg);

    int line_counter = 0;
    std::string line;
    while (std::getline(file, line)) {
        if (line.length() > 1) {
            line_counter++;
        }
    }
    file_count.lines = line_counter;

    file_count.files = 1;

    return file_count;
}

