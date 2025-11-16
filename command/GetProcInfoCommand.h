#pragma once
#include "Command.h"
#include <string>

class GetProcInfoCommand : public Command{
    public:
    void execute() override;
    GetProcInfoCommand(int replyfd, const std::string& nrproces);
    private:
    int replyfd;
    std::string nrproces;
};