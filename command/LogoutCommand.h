#pragma once
#include "Command.h"

class LogoutCommand : public Command{
    public:
    void execute() override;
    LogoutCommand(int replyfd);
    private:
    int replyfd;
};