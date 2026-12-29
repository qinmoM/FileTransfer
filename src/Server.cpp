#include "app/Server.h"
#include "qinmo/tool.h"

namespace my
{

bool parseCookie(qinmo::StringView cookie, qinmo::StringView name, qinmo::StringView& value)
{
    value = {};

    if (name.empty())
        return false;

    std::size_t begin = 0;
    while (begin < cookie.size())
    {
        while (begin < cookie.size() &&
               (cookie[begin] == ';' || std::isspace(static_cast<unsigned char>(cookie[begin]))))
        {
            ++begin;
        }

        if (begin == cookie.size())
            break;

        const std::size_t end = cookie.find(';', begin);
        const std::size_t pairEnd = end == qinmo::StringView::npos ? cookie.size() : end;
        const std::size_t equal = cookie.find('=', begin);

        if (equal != qinmo::StringView::npos && equal < pairEnd)
        {
            std::size_t nameBegin = begin;
            std::size_t nameEnd = equal;
            while (nameBegin < nameEnd &&
                   std::isspace(static_cast<unsigned char>(cookie[nameBegin])))
            {
                ++nameBegin;
            }
            while (nameEnd > nameBegin &&
                   std::isspace(static_cast<unsigned char>(cookie[nameEnd - 1])))
            {
                --nameEnd;
            }

            if (qinmo::StringView(cookie.data() + nameBegin, nameEnd - nameBegin) == name)
            {
                std::size_t valueBegin = equal + 1;
                std::size_t valueEnd = pairEnd;
                while (valueBegin < valueEnd &&
                       std::isspace(static_cast<unsigned char>(cookie[valueBegin])))
                {
                    ++valueBegin;
                }
                while (valueEnd > valueBegin &&
                       std::isspace(static_cast<unsigned char>(cookie[valueEnd - 1])))
                {
                    --valueEnd;
                }

                value = qinmo::StringView(cookie.data() + valueBegin, valueEnd - valueBegin);
                return true;
            }
        }

        if (end == qinmo::StringView::npos)
            break;
        begin = end + 1;
    }

    return false;
}



Server::Server(qinmo::net::EventLoop* loop, const qinmo::net::InetAddr& listenAddr, unsigned int numSubThread)
    : server_(loop, listenAddr, numSubThread, false)
    , authController_(users_, sessions_)
    , routes_(RouteType::None)
{
    // set route
    routes_.add(Method::Get, "/", RouteType::Index);
    routes_.add(Method::Post, "/api/auth/register", RouteType::Register);
    routes_.add(Method::Post, "/api/auth/login", RouteType::Login);
    routes_.add(Method::Post, "/api/auth/logout", RouteType::Logout);

    // add contexts
    server_.setConnectFunc([this](Context& context) { contexts_.add(context.connection()); });
    server_.setDisconnectFunc([this](Context& context) { contexts_.release(context.connection()); });

    // set callback
    server_.setHeadersFunc(
        [this](Context& context)
        {
            ContextType& contextTemp = contexts_.getContext(context.connection());
            contextTemp.body.clear();
            contextTemp.routeResult = routes_.match(context.reqMethod(), context.reqPath());
        });
    server_.setMessageFunc([this](Context& context, qinmo::StringView sv)
        {
            contexts_.getContext(context.connection()).body.append(sv.data(), sv.size());
        });
    server_.setCompleteFunc(
        [this](Context& context)
        {
            auto ct = contexts_.getContext(context.connection());
            // invalid request
            if (!ct.routeResult.isMatched() || RouteType::None == ct.routeResult.getRoute())
            {
                // if (Method::Get == context.reqMethod())
                //     sendHtml(context, StateCode::Code200, context.reqPath());
                // else
                //     sendJsonInvalid(context);

                QINMO_DEBUG("not match : ", context.resEnd());
                return;
            }

            context.resSetKeepAlive();
            context.resSetHeader("Cache-Control", "no-store");

            // different route
            switch (ct.routeResult.getRoute())
            {
                case RouteType::Register: authController_.registerUser(context, { ct.body.data(), ct.body.size() }); break;
                case RouteType::Login: authController_.login(context, { ct.body.data(), ct.body.size() }); break;
                case RouteType::Logout: authController_.logout(context, { ct.body.data(), ct.body.size() }); break;
                case RouteType::Index: indexMessage(context); break;
            }

            if (!context.resEnd())
                context.conClose();
        });
}

void Server::start()
{
    server_.start();
}

} // my
