#include "controller/StaticFileController.h"
#include "utils/ContextUtils.h"
#include "utils/HttpUtils.h"

namespace my
{

void StaticFileController::index(Context& context)
{
    ;
}

void StaticFileController::handle(Context& context)
{
    using StateCode = context::StateCode;

    std::string content;
    Result res = service_.readFile(context.reqPath(), content);
    if (Result::Success == res)
        return context::sendContent(context, StateCode::Code200, content, http::MimeTypes::getTypeByPath(context.reqPath()));

    qinmo::StringView mime = http::MimeTypes::getType(".html");
    switch (res)
    {
        case Result::Forbidden: context::sendContent(context, StateCode::Code403, "<h1>403 Forbidden</h1>", mime); break;
        case Result::NotFound: context::sendContent(context, StateCode::Code404, "<h1>404 Not Found</h1>", mime); break;
        case Result::ParameterError: context::sendContent(context, StateCode::Code400, "<h1>400 Bad Request</h1>", mime); break;
        case Result::InternalError:
        default:
            context::sendContent(context, StateCode::Code500, "", mime);
    }
}
} // namespace my
