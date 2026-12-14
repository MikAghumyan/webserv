#ifndef CONFIGTOKENIZER_HPP
#define CONFIGTOKENIZER_HPP

#include <string>
#include <vector>

class ConfigTokenizer
{
public:
    static std::vector<std::string> tokenizeFile(const std::string &filepath);

private:
    static std::string stripComment(const std::string &line);
    static std::string padDelimiters(const std::string &line);
};

#endif

