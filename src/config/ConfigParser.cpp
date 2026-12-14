#include "config/ConfigParser.hpp"
#include "config/ConfigTokenizer.hpp"
#include <stdexcept>
#include <cstdlib>
#include <cctype>
#include <limits>

ConfigParser::ConfigParser(const std::vector<std::string> &tokens)
    : _tokens(tokens), _pos(0) {}

ConfigParser::~ConfigParser() {}

std::vector<ServerConfig> ConfigParser::parseFile(const std::string &filepath)
{
    std::vector<std::string> tokens = ConfigTokenizer::tokenizeFile(filepath);
    ConfigParser parser(tokens);
    return parser.parse();
}

std::vector<ServerConfig> ConfigParser::parse()
{
    std::vector<ServerConfig> servers;

    while (!isAtEnd())
    {
        if (peek() == "server")
            servers.push_back(parseServerBlock());
        else
            throw std::runtime_error("Config error: unexpected top-level token '" + peek() + "'");
    }

    if (servers.empty())
        throw std::runtime_error("Config error: configuration must contain at least one 'server' block");

    return servers;
}

// ============================================================================
// Token Cursor Helpers
// ============================================================================

bool ConfigParser::isAtEnd() const
{
    return _pos >= _tokens.size();
}

const std::string &ConfigParser::peek() const
{
    if (isAtEnd())
        throw std::runtime_error("Config syntax error: unexpected end of file");
    return _tokens[_pos];
}

const std::string &ConfigParser::next()
{
    const std::string &tok = peek();
    ++_pos;
    return tok;
}

void ConfigParser::expect(const std::string &expected)
{
    if (isAtEnd() || _tokens[_pos] != expected)
    {
        std::string found = isAtEnd() ? "EOF" : _tokens[_pos];
        throw std::runtime_error("Config syntax error: expected '" + expected + "', got '" + found + "'");
    }
    ++_pos;
}

// ============================================================================
// Block Parsers
// ============================================================================

ServerConfig ConfigParser::parseServerBlock()
{
    ServerConfig server;

    expect("server");
    expect("{");

    while (!isAtEnd() && peek() != "}")
    {
        std::string directive = next();

        if (directive == "listen")
            parseListen(server);
        else if (directive == "server_name")
            parseServerName(server);
        else if (directive == "client_max_body_size")
            parseClientMaxBodySize(server);
        else if (directive == "error_page")
            parseErrorPage(server);
        else if (directive == "location")
            server.routes.push_back(parseLocationBlock());
        else
            throw std::runtime_error("Config error: unknown server directive '" + directive + "'");
    }

    expect("}");
    return server;
}

RouteConfig ConfigParser::parseLocationBlock()
{
    RouteConfig route;

    if (peek() == "{")
        throw std::runtime_error("Config error: missing path in 'location' block");
    route.path = next();
    expect("{");

    while (!isAtEnd() && peek() != "}")
    {
        std::string directive = next();

        if (directive == "allow_methods")
            parseAllowMethods(route);
        else if (directive == "root")
            parseRoot(route);
        else if (directive == "index")
            parseIndex(route);
        else if (directive == "autoindex")
            parseAutoindex(route);
        else if (directive == "upload_store")
            parseUploadStore(route);
        else if (directive == "return")
            parseReturn(route);
        else if (directive == "cgi_ext")
            parseCgiExt(route);
        else
            throw std::runtime_error("Config error: unknown location directive '" + directive + "'");
    }

    expect("}");
    return route;
}

// ============================================================================
// Server Directive Handlers
// ============================================================================

void ConfigParser::parseListen(ServerConfig &server)
{
    std::string val = next();
    size_t colon = val.find(':');

    if (colon != std::string::npos)
    {
        server.host = val.substr(0, colon);
        server.port = toPositiveInt(val.substr(colon + 1), "listen port");
    }
    else
    {
        server.port = toPositiveInt(val, "listen port");
    }

    if (server.port < 1 || server.port > 65535)
        throw std::runtime_error("Config error: port out of valid range (1-65535)");

    expect(";");
}

void ConfigParser::parseServerName(ServerConfig &server)
{
    if (isAtEnd() || peek() == ";" || peek() == "{" || peek() == "}")
        throw std::runtime_error("Config error: 'server_name' requires a value");
    server.server_name = next();
    expect(";");
}

void ConfigParser::parseClientMaxBodySize(ServerConfig &server)
{
    server.client_max_body_size = toByteSize(next());
    expect(";");
}

void ConfigParser::parseErrorPage(ServerConfig &server)
{
    std::vector<int> codes;

    while (!isAtEnd() && peek() != ";" && std::isdigit(static_cast<unsigned char>(peek()[0])))
    {
        codes.push_back(toPositiveInt(next(), "error_page status code"));
        if (codes.back() < 100 || codes.back() > 599)
            throw std::runtime_error("Config error: 'error_page' status code must be between 100 and 599");
    }

    if (codes.empty() || peek() == ";")
        throw std::runtime_error("Config error: 'error_page' requires status code(s) and a path");

    std::string pagePath = next();
    for (size_t i = 0; i < codes.size(); ++i)
        server.error_pages[codes[i]] = pagePath;

    expect(";");
}

// ============================================================================
// Route Directive Handlers
// ============================================================================

void ConfigParser::parseAllowMethods(RouteConfig &route)
{
    route.methods.clear();
    while (!isAtEnd() && peek() != ";")
    {
        std::string method = next();
        if (method != "GET" && method != "POST" && method != "DELETE" && method != "HEAD")
            throw std::runtime_error("Config error: unsupported HTTP method '" + method + "'");
        route.methods.push_back(method);
    }

    if (route.methods.empty())
        throw std::runtime_error("Config error: 'allow_methods' requires at least one method");

    expect(";");
}

void ConfigParser::parseRoot(RouteConfig &route)
{
    route.root = next();
    expect(";");
}

void ConfigParser::parseIndex(RouteConfig &route)
{
    route.index = next();
    expect(";");
}

void ConfigParser::parseAutoindex(RouteConfig &route)
{
    std::string val = next();
    if (val == "on")
        route.autoindex = true;
    else if (val == "off")
        route.autoindex = false;
    else
        throw std::runtime_error("Config error: 'autoindex' must be 'on' or 'off'");
    expect(";");
}

void ConfigParser::parseUploadStore(RouteConfig &route)
{
    route.upload_path = next();
    expect(";");
}

void ConfigParser::parseReturn(RouteConfig &route)
{
    route.redirect.code = toPositiveInt(next(), "return status code");
    if (route.redirect.code < 100 || route.redirect.code > 599)
        throw std::runtime_error("Config error: 'return' status code must be between 100 and 599");
    route.redirect.url = next();
    expect(";");
}

void ConfigParser::parseCgiExt(RouteConfig &route)
{
    std::string ext = next();
    std::string bin = next();
    route.cgi[ext] = bin;
    expect(";");
}

// ============================================================================
// Value Conversion Helpers
// ============================================================================

int ConfigParser::toPositiveInt(const std::string &str, const std::string &context)
{
    if (str.empty())
        throw std::runtime_error("Config error: empty number in " + context);

    for (size_t i = 0; i < str.size(); ++i)
    {
        if (!std::isdigit(static_cast<unsigned char>(str[i])))
            throw std::runtime_error("Config error: invalid number '" + str + "' in " + context);
    }

    long val = std::strtol(str.c_str(), NULL, 10);
    if (val < 0 || val > 2147483647L)
        throw std::runtime_error("Config error: number out of range '" + str + "' in " + context);

    return static_cast<int>(val);
}

size_t ConfigParser::toByteSize(const std::string &str)
{
    if (str.empty())
        throw std::runtime_error("Config error: empty client_max_body_size");

    size_t multiplier = 1;
    const char last = str[str.size() - 1];

    if (last == 'k' || last == 'K')
        multiplier = 1024UL;
    else if (last == 'm' || last == 'M')
        multiplier = 1024UL * 1024UL;
    else if (last == 'g' || last == 'G')
        multiplier = 1024UL * 1024UL * 1024UL;

    const size_t digitCount = multiplier == 1 ? str.size() : str.size() - 1;
    if (digitCount == 0)
        throw std::runtime_error("Config error: invalid client_max_body_size '" + str + "'");

    size_t value = 0;
    const size_t maxUnits = std::numeric_limits<size_t>::max() / multiplier;
    for (size_t i = 0; i < digitCount; ++i)
    {
        if (!std::isdigit(static_cast<unsigned char>(str[i])))
            throw std::runtime_error("Config error: invalid client_max_body_size '" + str + "'");

        const size_t digit = str[i] - '0';
        if (value > (maxUnits - digit) / 10)
            throw std::runtime_error("Config error: client_max_body_size out of range '" + str + "'");
        value = value * 10 + digit;
    }

    return value * multiplier;
}
