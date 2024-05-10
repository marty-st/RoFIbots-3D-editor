#ifndef JSON_LOADER_INCLUDED
#define JSON_LOADER_INCLUDED

#include <boost/json.hpp>

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

void save_configuration(const boost::json::value &value, const std::filesystem::path directory, const char* file_name);
void pretty_print( std::ostream& os, boost::json::value const& jv, std::string* indent = nullptr );

#endif