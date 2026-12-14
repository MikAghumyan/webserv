#ifndef ROUTECONFIG_HPP
#define ROUTECONFIG_HPP

#include <string>
#include <vector>
#include <map>

struct RouteConfig
{
    struct Redirect
    {
        int code;
        std::string url;
        Redirect() : code(0) {}
    };

    std::string path;
    std::vector<std::string> methods;
    std::string root;
    std::string index;
    bool autoindex;
    std::string upload_path;
    Redirect redirect;
    std::map<std::string, std::string> cgi;

    RouteConfig();
};

#endif