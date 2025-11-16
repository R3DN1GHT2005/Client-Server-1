#include "UnknowCommand.h"
#include "../server/error/CommandException.h"
#include <string>
#include <unistd.h>

UnknowCommand::UnknowCommand(int replyfd1)
    : replyfd(replyfd1)
{
}


void UnknowCommand::execute()
{
    throw InvalidCommandException("The command is invalid!",replyfd);
}