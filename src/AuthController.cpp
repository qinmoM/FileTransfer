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
    json::Json js;

    if (!json::parse(body, js))
        return context::sendJsonByResult(context, ResultCode::FailedParseformat);

    if (!json::hasString(js, "email") || !json::hasString(js, "password"))
        return context::sendJsonByResult(context, ResultCode::InvalidRequest);

    std::string token;
    ResultCode result = service_.login(js["email"], js["password"], token);
    if (ResultCode::Success == result && !context::setCookie(context, token, 86400))
    {
        QINMO_ERROR("failed to set token in cookie");
        context.conClose();
        return;
    }

    context::sendJsonByResult(context, result);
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
