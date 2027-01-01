#pragma once

#include "service/StaticFileService.h"
#include "qinmo/net/http/Context.h"

namespace my
{

class StaticFileController
{
public:
    using Context = qinmo::net::http::Context;
    using Result = StaticFileService::Result;

    explicit StaticFileController(std::string root)
        : service_(std::move(root))
    { }

    void index(Context& context);
    void handle(Context& context);

private:
    StaticFileService service_;

};
} // namespace my
