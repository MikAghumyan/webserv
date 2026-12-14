#ifndef CONFIGPARSER_HPP
#define CONFIGPARSER_HPP

#include <string>
#include <vector>
#include "config/ServerConfig.hpp"
#include "config/RouteConfig.hpp"

class ConfigParser
{
public:
    explicit ConfigParser(const std::vector<std::string> &tokens);
    ~ConfigParser();

    static std::vector<ServerConfig> parseFile(const std::string &filepath);
    std::vector<ServerConfig> parse();

private:
    const std::vector<std::string> &_tokens;
    size_t _pos;

    // Token cursor helpers
    bool isAtEnd() const;
    const std::string &peek() const;
    const std::string &next();
    void expect(const std::string &expected);

    // Block parsers
    ServerConfig parseServerBlock();
    RouteConfig parseLocationBlock();

    // Server directive handlers
    void parseListen(ServerConfig &server);
    void parseServerName(ServerConfig &server);
    void parseClientMaxBodySize(ServerConfig &server);
    void parseErrorPage(ServerConfig &server);

    // Route directive handlers
    void parseAllowMethods(RouteConfig &route);
    void parseRoot(RouteConfig &route);
    void parseIndex(RouteConfig &route);
    void parseAutoindex(RouteConfig &route);
    void parseUploadStore(RouteConfig &route);
    void parseReturn(RouteConfig &route);
    void parseCgiExt(RouteConfig &route);

    // Value conversion helpers
    static int toPositiveInt(const std::string &str, const std::string &context);
    static size_t toByteSize(const std::string &str);
};

#endif
