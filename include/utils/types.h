#pragma once

#include <openssl/evp.h>
#include <openssl/rand.h>
#include <argon2.h>
#include <qinmo/tool/StringView.h>
#include <limits>

namespace my
{


enum class RouteType
{
    None,
    Register,
    Login,
    Logout,
    Index
};



enum class ResultCode
{
    Success = 0,                    // ok
    InvalidRequest = 1,             // invalid request
    FailedParseformat = 2,          // failed to parse format
    EmailRegistered = 3,            // email has been registered
    IncorrectEmailOrPassword = 4,   // incorrect email or password
    InternalError = 5               // system error
};
} // namespace my