#include "service/AuthService.h"
#include "utils/crypto.h"

namespace my
{

ResultCode AuthService::registerUser(qinmo::StringView email, qinmo::StringView password)
{
    std::string normalizedEmail(email.data(), email.size());
    normalizeEmail(normalizedEmail);
    if (!validateRegister({ normalizedEmail.data(), normalizedEmail.size() }, password))
        return ResultCode::InvalidRequest;

    std::string passwordHash = crypto::argon2id_encoded(password);
    if (passwordHash.empty())
        return ResultCode::InternalError;

    User user;
    user.email = normalizedEmail;
    user.password_hash = passwordHash;
    bool isEmailRepeat = false;
    if (!users_.insert(user, isEmailRepeat))
    {
        if (!isEmailRepeat)
            return ResultCode::InternalError;

        return ResultCode::EmailRegistered;
    }

    return ResultCode::Success;
}

ResultCode AuthService::login(qinmo::StringView email, qinmo::StringView password, std::string& token);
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

ResultCode AuthService::authenticate(qinmo::StringView token);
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

ResultCode AuthService::logout(qinmo::StringView token);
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

} // namespace my