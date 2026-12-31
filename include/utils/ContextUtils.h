#pragma once

#include "utils/JsonUtils.h"
#include <qinmo/net/http/Context.h>
#include <fstream>


namespace my::context
{

using Context = qinmo::net::http::Context;
using StateCode = qinmo::net::http::StateCode;
using Json = my::json::Json;


class MimeTypes
{
public:
    static qinmo::StringView getTypeByPath(qinmo::StringView path)
    {
        std::size_t pos = path.rfind('.');
        if (pos == qinmo::StringView::npos)
            return "application/octet-stream";

        std::size_t slash = path.rfind('/');
        if (slash != qinmo::StringView::npos && pos < slash)
            return "application/octet-stream";

        std::string ext(path.data() + pos, path.size() - pos);
        for (char& c : ext)
            c = qinmo::toLower(c);

        const auto& types = getMap();
        auto it = types.find(ext);
        if (it != types.end())
            return it->second;

        return "application/octet-stream";
    }

    static qinmo::StringView getType(qinmo::StringView name)
    {
        const auto& types = getMap();
        auto it = types.find({ name.data(), name.size() });

        if (it != types.end())
            return it->second;

        return "application/octet-stream";
    }

private:
    static const std::unordered_map<std::string, std::string>& getMap()
    {
        static const std::unordered_map<std::string, std::string> mimeTypes = {
            {".html", "text/html; charset=utf-8"},
            {".css",  "text/css; charset=utf-8"},
            {".js",   "text/javascript; charset=utf-8"},
            {".txt",  "text/plain; charset=utf-8"},
            {".xml",  "application/xml; charset=utf-8"},
            {".json", "application/json"},
            {".svg",  "image/svg+xml"},
            {".png",  "image/png"},
            {".jpg",  "image/jpeg"},
            {".pdf",  "application/pdf"},
            {".zip",  "application/zip"}
        };
        return mimeTypes;
    }
};



inline bool setCookie(Context& context, const std::string& base64url, uint64_t maxAgeSeconds)
{
    return context.resSetHeader("Set-Cookie", "session=" + base64url + 
        "; Path=/; HttpOnly; SameSite=Lax; Max-Age=" + std::to_string(maxAgeSeconds));
}



inline void send(Context& context, StateCode stateCode, qinmo::StringView res)
{
    if (!context.resSetStateCode(stateCode) ||
        !context.resSetLength(res.size()) ||
        !context.resSend(res) )
    {
        QINMO_ERROR("failed to send in context, close connection. fd=", context.connection()->getfd());
        context.conClose();
    }
}


inline void sendContent(Context& context, StateCode stateCode, qinmo::StringView data, qinmo::StringView mimeType)
{
    if (!context.resSetHeader("Content-Type", mimeType))
    {
        QINMO_ERROR("failed to set type, close connection. fd=", context.connection()->getfd(),
            " type=", mimeType);

        return context.conClose();
    }
    send(context, stateCode, data);
}


inline void sendJson(Context& context, StateCode stateCode, ResultCode code, qinmo::StringView message, const Json& data)
{
    my::json::Json response;
    response["code"] = static_cast<int>(code);
    response["message"] = std::string(message.data(), message.size());
    response["data"] = data;
    std::string res = response.dump();
    sendContent(context, stateCode, { res.data(), res.size() }, "application/json");
}
inline void sendJsonByResult(Context& context, ResultCode code, const Json& data = nullptr)
{
    StateCode sc = StateCode::Unknown;
    std::string message;

    switch (code)
    {
        case ResultCode::Success: sc = StateCode::Code200; message = "success"; break;
        case ResultCode::InvalidRequest: sc = StateCode::Code400; message = "invalid request"; break;
        case ResultCode::InternalError: sc = StateCode::Code500; message = "system error"; break;
        case ResultCode::IncorrectEmailOrPassword: sc = StateCode::Code401; message = "invaild email or password"; break;
        case ResultCode::FailedParseformat: sc = StateCode::Code400; message = "failed to parse format"; break;
        case ResultCode::EmailRegistered: sc = StateCode::Code409; message = "email already exists"; break;
        default:
            QINMO_ERROR("unknown ResultCode");
            code = ResultCode::InternalError;
            sc = StateCode::Code500;
            message = "system error";
    }

    sendJson(context, sc, code, message, data);
}

} // namespace my::context
