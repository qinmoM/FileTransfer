#pragma once

#include "service/AuthService.h"
#include "qinmo/net/http/Context.h"

namespace my
{

class AuthController
{
public:
    using Context = qinmo::net::http::Context;

    explicit AuthController(UserModel& users, UserSessionModel& sessions)
        : service_(users, sessions)
    { }

    void registerUser(Context& context, qinmo::StringView body);
    // {
    //     RegisterRequest request;
    //
    //     if (!HttpRequest::parseJson(context.body(), request))
    //         return HttpResponse::invalid(context);
    //
    //     RegisterResult result = service_.registerUser(request.email, request.password);
    //
    //     if (!result)
    //         return HttpResponse::fromError(context, result.error);
    //
    //     HttpResponse::sendJson(context, 200, ResultCode::Success, "success");
    // }

    void login(Context& context, qinmo::StringView body);
    // {
    //     LoginRequest request;
    //
    //     if (!HttpRequest::parseJson(context.body(), request))
    //         return HttpResponse::invalid(context);
    //
    //     LoginResult result = service_.login(request.email, request.password);
    //
    //     if (!result)
    //         return HttpResponse::fromError(context, result.error);
    //
    //     // Cookie belongs to HTTP layer.
    //     Cookie::setSessionToken(context, result.token);
    //
    //     HttpResponse::sendJson(context, 200, ResultCode::Success, "success");
    // }

    void logout(Context& context, qinmo::StringView body);
    // {
    //     std::string token;
    //
    //     if (Cookie::getSessionToken(context, token))
    //         service_.logout(token);
    //
    //     Cookie::clearSession(context);
    //
    //     HttpResponse::sendJson(context, 200, ResultCode::Success, "success");
    // }

private:
    AuthService service_;

};
} // namespace my
