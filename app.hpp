#pragma once
#include "ctf.hpp"
#include "analysis.hpp"

void pretty_result(const counter& c, const std::string& ext);

int run_app(flag_content& args, bool verb);