#pragma once
#include "Command.h"

class GetLoggedUsersCommand : public Command{
    public:
    void execute() override;
    GetLoggedUsersCommand(int replyfd);
    private:
    int replyfd;
};