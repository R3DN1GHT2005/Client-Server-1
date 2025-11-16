#pragma once
#include "Command.h"

class UnknowCommand : public Command{
    public:
    void execute() override;
    UnknowCommand(int replyfd);
    private:
    int replyfd;
};