
// v0.1.0, 27-12-26, dnz
////////////////////////////////////

#include <iostream>
//ctf header contains string, vector, optional and filesystem
#include "ctf.hpp"
#include "app.hpp"

const std::string VERSION = "countln version 0.1.0 (initial working version)";
const std::string INSTR = "Usage: $ countln [path] [extension] <flags>";

// checks the early exit conditions
bool help_version(flag_content& args) {
    if (!args.valid || args.help) {
        std::cout << INSTR << "\n";
        return true;
    }
    if (args.version) {
        std::cout << VERSION << "\n";
        return true;
    }
    // check if at least 1 arg is supplied or more than 2
    if (args.num_of_args() < 1 || args.num_of_args() > 2) {
        std::cout << INSTR << "\n";
        return true;
    }
    return false;
}


int main(int argc, char *argv[]) {
    /// Start by collecting the CLI arguments
    // process cli arguments captures the args and flags in a flag content struct
    flag_content args = process_cli_arguments(argc, argv);
    // check the valid, help and version fields via helper function. exit early if necessary.
    bool exit_early = help_version(args);
    if (exit_early) return 0;
    // set verbose flag.
    bool verbose_flag = args.flag_exists("--verbose");
    if (verbose_flag) {
        std::cout << "Running countln in verbose mode.\n";
        std::cout << args.dump_args();
        std::cout << "Finished processing args, proceeding to app.\n";
    }
    // run_app leads to app.cpp, contains the analysis and output
    return run_app(args, verbose_flag);
}