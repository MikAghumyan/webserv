#ifndef SERVERCONFIG_HPP
#define SERVERCONFIG_HPP

#include <string>
#include <vector>
#include <map>
#include "RouteConfig.hpp"

struct ServerConfig
{
    std::string host;
    int port;
    std::string server_name;
    size_t client_max_body_size;
    std::map<int, std::string> error_pages;
    std::vector<RouteConfig> routes;

    ServerConfig();
};

#endif