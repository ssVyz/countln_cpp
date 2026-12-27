
#include "ctf.hpp"
#include "app.hpp"
#include "analysis.hpp"



void pretty_result(const Counter& c, const std::string& ext) {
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
    if (args.num_of_args() == 2) {
        std::vector<std::string> exts_lst;
        std::string ext1 = args.fetch_arg_content(1).value();
        exts_lst.push_back(ext1);
        exts.extensions = exts_lst;
        if (verb) std::cout << "Found the following extension: " << ext1 << "\n";
    }
    // hidden flag
    bool find_hidden = false; //PRELIMINARY
    //// insert further flag functions
    
    /// go to analysis loop
    filepath_container files_lst = find_files_starter(wd, exts, verb, find_hidden);
    /// execute count
    Counter c{0, 0, 0};
    if (files_lst.has_paths()) c = execute_count(files_lst.paths);

    // use the old pretty_result to print a result
    pretty_result(c, ext1);

    return 0;
}





