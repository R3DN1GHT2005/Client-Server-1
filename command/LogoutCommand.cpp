#include "LogoutCommand.h"
#include "../server/SessionManager.h"
#include <unistd.h>
#include <string>
#include "../server/error/CommandException.h"

LogoutCommand::LogoutCommand(int replyfd1)
    : replyfd(replyfd1)
{
}

void LogoutCommand::execute()
{   if (!SessionManager::getInstance().isAuthenticated()) {
        throw AuthException("You need to login!",replyfd);
        return;
    }

    SessionManager::getInstance().logout();
    std::string raspund = "User disconnected!\n";
    int length = raspund.length();
    write(replyfd, &length, sizeof(length));
    write(replyfd, raspund.c_str(), raspund.length());
}