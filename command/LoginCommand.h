#pragma once
#include "Command.h"
#include <string>

class LoginCommand : public Command{
    public:
    void execute() override;
    LoginCommand(int replyfd, const std::string& name);
   private:
    int replyfd;
    std::string name;
    int cautauser(const std::string& name);
};