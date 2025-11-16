#include "QuitCommand.h"
#include "../server/SessionManager.h"
#include "../server/error/CommandException.h"
#include <string>
#include <unistd.h>

QuitCommand::QuitCommand(int replyfd1)
    : replyfd(replyfd1)
{
}

void QuitCommand::execute()
{
    SessionManager::getInstance().logout();
    std::string raspuns = "Quitting!\n";
    int lungime = raspuns.length();
    write(replyfd, &lungime, sizeof(int));
    write(replyfd, raspuns.c_str(), raspuns.length());
}