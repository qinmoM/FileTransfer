#include "controller/AuthController.h"
#include "utils/ContextUtils.h"
#include "utils/HttpUtils.h"

namespace my
{

void AuthController::registerUser(Context& context, qinmo::StringView body)
{
    json::Json js;
    if (!json::parse(body, js))
        return context::sendJsonByResult(context, ResultCode::FailedParseformat);

    if (!json::hasString(js, "email") || !json::hasString(js, "password"))
        return context::sendJsonByResult(context, ResultCode::InvalidRequest);

    ResultCode result = service_.registerUser(js["email"], js["password"]);
    context::sendJsonByResult(context, result);
}

void AuthController::login(Context& context, qinmo::StringView body)
{
    // LoginRequest request;

    // if (!json::parse(body, request))
    //     return context::invalid(context);

    // LoginResult result = service_.login(request.email, request.password);

    // if (!result)
    //     return context::fromError(context, result.error);

    // // Cookie belongs to HTTP layer.
    // Cookie::setSessionToken(context, result.token);

    // context::sendJson(context, 200, ResultCode::Success, "success");
}

void AuthController::logout(Context& context, qinmo::StringView body)
{
    // std::string token;

    // if (Cookie::getSessionToken(context, token))
    //     service_.logout(token);

    // Cookie::clearSession(context);

    // context::sendJson(context, 200, ResultCode::Success, "success");
}

} // namespace my
