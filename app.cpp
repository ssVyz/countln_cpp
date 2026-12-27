
#include "ctf.hpp"
#include "app.hpp"
#include "analysis.hpp"



void pretty_result(const counter& c, const std::string& ext) {
    std::cout << "Found " << c.files << " files with the extension " << ext << " in this directory tree.\n";
    std::cout << "Lines of code: " << c.lines << "\nChars (bytes): " << c.chars << "\n";
}



/// Main processing orchestrator
// args arrive as flag_content struct.
// 1. needs to process the path
// 2. needs to process the main file extension
int run_app(flag_content& args, bool verb) {
    // extracting path. checks if fetch arg path returns a nullopt. Otherwise fills wd with the path
    if (args.fetch_arg_path(0) == std::nullopt) {
        std::cout << "Invalid path provided";
        return 1;
    }
    std::filesystem::path wd = args.fetch_arg_path(0).value();
    if (verb) std::cout << "Found the following path: " << wd.string() << "\n";
    // initialize extension container. check if an extension is provided. If yes, push back to the extension container
    extensions_container exts;
    exts.extensions = std::nullopt;
    std::string ext1 = "UNINITIALIZED";
    if (args.num_of_args() == 2) {
        std::vector<std::string> exts_lst;
        ext1 = args.fetch_arg_content(1).value();
        exts_lst.push_back(ext1);
        exts.extensions = exts_lst;
        if (verb) std::cout << "Found the following extension: " << ext1 << "\n";
    }
    /// THIS NEEDS IMPROVEMENT,
    // 1. Should be able to type extension with or without dot. The dot should be added
    // 2. Should be able to provide any number of args to be used as extensions

    // hidden flag
    bool find_hidden = false; //PRELIMINARY
    //// THIS NEEDS IMPROVEMENT, insert further flag functions
    
    /// go to analysis loop
    filepath_container files_lst = find_files_starter(wd, exts, verb, find_hidden);
    /// execute count
    counter c{0, 0, 0};
    if (has_paths(files_lst)) c = execute_count(files_lst.paths.value());

    // use the old pretty_result to print a result
    pretty_result(c, ext1);
    // THIS NEEDS IMPROVEMENT, The old pretty_result function does not account for any_extension or multiple extensions
    // and does not show the working directory

    return 0;
}





