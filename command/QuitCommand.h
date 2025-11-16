#pragma once
#include "Command.h"

class QuitCommand : public Command{
    public:
    void execute() override;
    QuitCommand(int replyfd);
    private:
    int replyfd;

};