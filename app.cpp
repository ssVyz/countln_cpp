
#include "ctf.hpp"
#include "app.hpp"
#include "analysis.hpp"





/// Main processing orchestrator
// args arrive as flag_content struct.
// 1. needs to process the path
// 2. needs to process the main file extension
int run_app(flag_content& args, bool verb) {
    // extracting path. current path extract has no error handling
    std::filesystem::path wd = args.fetch_arg_path(0).value();
    if (verb) std::cout << "Found the following path: " << wd.string() << "\n";


    return 0;
}





