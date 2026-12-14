#include "config/ConfigTokenizer.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

std::string ConfigTokenizer::stripComment(const std::string &line)
{
    size_t commentPos = line.find('#');
    if (commentPos != std::string::npos)
        return line.substr(0, commentPos);
    return line;
}

std::string ConfigTokenizer::padDelimiters(const std::string &line)
{
    std::string padded;
    for (size_t i = 0; i < line.size(); ++i)
    {
        if (line[i] == '{' || line[i] == '}' || line[i] == ';')
        {
            padded += ' ';
            padded += line[i];
            padded += ' ';
        }
        else
        {
            padded += line[i];
        }
    }
    return padded;
}

std::vector<std::string> ConfigTokenizer::tokenizeFile(const std::string &filepath)
{
    std::ifstream file(filepath.c_str());
    if (!file.is_open())
        throw std::runtime_error("Config error: could not open file '" + filepath + "'");

    std::vector<std::string> tokens;
    std::string line;

    while (std::getline(file, line))
    {
        std::string clean = padDelimiters(stripComment(line));
        std::istringstream iss(clean);
        std::string token;
        while (iss >> token)
            tokens.push_back(token);
    }

    return tokens;
}
