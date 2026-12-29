#pragma once

#include "model/UserModel.h"
#include "model/UserSessionModel.h"
#include "utils/ResultCode.h"


namespace my
{

class StaticFileService
{
public:
    explicit StaticFileService(std::string root)
        : root_(std::move(root))
    { }

    ResultCode readFile(qinmo::StringView path, std::string& content);

    qinmo::StringView getMimeType(qinmo::StringView path) const;

private:
    std::string root_;

};

} // namespace my
