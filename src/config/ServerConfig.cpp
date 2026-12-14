#include "config/RouteConfig.hpp"
#include "config/ServerConfig.hpp"

ServerConfig::ServerConfig() : host("0.0.0.0"), port(8080), client_max_body_size(1024 * 1024) {}