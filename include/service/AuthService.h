#pragma once

#include "model/UserModel.h"
#include "model/UserSessionModel.h"
#include "utils/ResultCode.h"


namespace my
{

class AuthService
{
public:
    AuthService(UserModel& users, UserSessionModel& sessions)
        : users_(users)
        , sessions_(sessions)
    { }

    ResultCode registerUser(qinmo::StringView email, qinmo::StringView password);
    // {
    //     std::string normalizedEmail = normalizeEmail(email);
    //
    //     if (!validateRegister(normalizedEmail, password))
    //         return AuthError::InvalidArgument;
    //
    //     std::string passwordHash = PasswordHash::hash(password);
    //
    //     if (passwordHash.empty())
    //         return AuthError::InternalError;
    //
    //     User user;
    //     user.email = normalizedEmail;
    //     user.password_hash = passwordHash;
    //
    //     if (!users_.insert(user))
    //         return AuthError::EmailAlreadyExists;
    //
    //     return {};
    // }

    ResultCode login(qinmo::StringView email, qinmo::StringView password, std::string& token);
    // {
    //     std::string normalizedEmail = normalizeEmail(email);
    //
    //     User user;
    //
    //     if (!users_.queryByEmail(normalizedEmail, user))
    //         return AuthError::IncorrectEmailOrPassword;
    //
    //     if (!PasswordHash::verify(user.password_hash, password))
    //         return AuthError::IncorrectEmailOrPassword;
    //
    //     // Generate random token
    //     std::string token = Random::generateToken();
    //
    //     std::string tokenHash = Sha256::digest(token);
    //
    //     UserSession session;
    //     session.user_id = user.id;
    //     session.token_hash = tokenHash;
    //     session.expires_at = calculateExpiration();
    //
    //     if (!sessions_.insert(session))
    //         return AuthError::DatabaseError;
    //
    //     LoginResult result;
    //     result.token = std::move(token);
    //     result.userId = user.id;
    //
    //     return result;
    // }

    ResultCode authenticate(qinmo::StringView token);
    // {
    //     if (token.empty())
    //         return AuthError::InvalidToken;
    //
    //     std::string tokenHash = Sha256::digest(token);
    //
    //     UserSession session;
    //
    //     if (!sessions_.findByTokenHash(tokenHash, session))
    //         return AuthError::InvalidToken;
    //
    //     if (session.revoked_at != 0)
    //         return AuthError::InvalidToken;
    //
    //     if (session.expires_at <= currentTime())
    //         return AuthError::SessionExpired;
    //
    //     AuthResult result;
    //     result.userId = session.user_id;
    //
    //     return result;
    // }

    ResultCode logout(qinmo::StringView token);
    // {
    //     if (token.empty())
    //         return AuthError::InvalidToken;
    //
    //     std::string tokenHash = Sha256::digest(token);
    //
    //     if (!sessions_.revokeByTokenHash(tokenHash))
    //         return AuthError::DatabaseError;
    //
    //     return {};
    // }

private:
    UserModel& users_;
    UserSessionModel& sessions_;

};

} // namespace my
