#pragma once

#include "controller/AuthController.h"
#include "json.hpp"
#include <qinmo/net.h>

namespace my
{

class Server
{
public:
    Server(qinmo::net::EventLoop* loop, const qinmo::net::InetAddr& listenAddr, unsigned int numSubThread);
    ~Server() = default;

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    Server(Server&&) = delete;
    Server& operator=(Server&&) = delete;

    void start();

private:
    enum class RouteType
    {
        None,
        Register,
        Login,
        Logout,
        Index
    };

    // using json = nlohmann::json;
    using Context = qinmo::net::http::Context;
    // using Error = Context::Error;
    template <typename T>
    using Contexts = qinmo::net::Contexts<T>;
    using Method = qinmo::net::http::Method;
    using StateCode = qinmo::net::http::StateCode;
    using HttpServer = qinmo::net::http::Server;
    using RouteRules = qinmo::net::http::RouteRules<RouteType>;
    using RouteResult = qinmo::net::http::RouteResult<RouteType>;
    using CRTcpConnPtr = qinmo::net::CRTcpConnPtr;
    using Handle = std::function<void(Context&, qinmo::StringView)>;

    // const std::size_t tokenHashSize = 32;

private:
    void addRoute(Method method, qinmo::StringView pattern, RouteType mappedValue, Handle handle);

    HttpServer server_;
    RouteRules routes_;

    AuthController authController_;

    Contexts<RouteResult> routeResults_;
    Contexts<std::string> bodies_;

    UserModel users_;
    UserSessionModel sessions_;
};
} // namespace my