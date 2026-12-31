#pragma once

#include "utils/JsonUtils.h"
#include <qinmo/net/http/Context.h>
#include <fstream>


namespace my::context
{

using Context = qinmo::net::http::Context;
using StateCode = qinmo::net::http::StateCode;
using Json = my::json::Json;


inline void sendJson(Context& context, StateCode stateCode, ResultCode code, qinmo::StringView message, const Json& data)
{
    my::json::Json response;
    response["code"] = static_cast<int>(code);
    response["message"] = std::string(message.data(), message.size());
    response["data"] = data;
    std::string res = response.dump();

    if (!context.resSetStateCode(stateCode) ||
        !context.resSetHeader("Content-Type", "application/json; charset=utf-8") ||
        !context.resSetLength(res.size()) ||
        !context.resSend(res) )
    {
        QINMO_ERROR("failed to send json, close connection");
        context.conClose();
    }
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



inline void sendFile(Context& context, StateCode stateCode, qinmo::StringView path)
{
    // std::string str;
    // std::ifstream fs("../res" + path.to_string(), std::ios::in);
    // if (!fs.is_open())
    //     return sendNotFound(context);

    // fs.seekg(0, std::ios::end);
    // std::size_t len = fs.tellg();
    // fs.seekg(0, std::ios::beg);
    // str.resize(len);
    // fs.read(&(str[0]), str.size());
    // if (!fs && !fs.eof())
    //     return sendJsonInternalError(context);

    // if (!context.resSetStateCode(stateCode) ||
    //     !context.resSetHeader("Content-Type", "text/html; charset=utf-8") ||
    //     !context.resSetLength(str.size()) ||
    //     !context.resSend(str) )
    // {
    //     QINMO_DEBUG("failed to send html, close connection");
    //     context.conClose();
    // }
}



inline bool setCookie(Context& context, const std::string& base64url, uint64_t maxAgeSeconds)
{
    return context.resSetHeader("Set-Cookie", "session=" + base64url + 
        "; Path=/; HttpOnly; SameSite=Lax; Max-Age=" + std::to_string(maxAgeSeconds));
}

} // namespace my::context
