#include "config/ConfigParser.hpp"
#include <iostream>

int main(int argc, char **argv)
{
    if (argc > 2)
    {
        std::cerr << "Usage: ./webserv [configuration file]" << std::endl;
        return 1;
    }

    std::string configPath = (argc == 2) ? argv[1] : "configs/default.conf";

    try
    {
        std::vector<ServerConfig> servers = ConfigParser::parseFile(configPath);
        std::cout << "Parsed " << servers.size() << " server(s) from " << configPath << ":\n";
        for (size_t i = 0; i < servers.size(); ++i)
        {
            const ServerConfig &s = servers[i];
            std::cout << "  [Server " << i << "] " << s.host << ":" << s.port
                      << " (server_name: " << s.server_name
                      << ", max_body: " << s.client_max_body_size << " bytes)\n";
            for (size_t j = 0; j < s.routes.size(); ++j)
            {
                const RouteConfig &r = s.routes[j];
                std::cout << "    - location " << r.path << " (root: " << r.root
                          << ", index: " << r.index
                          << ", autoindex: " << (r.autoindex ? "on" : "off") << ")\n";
            }
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}

