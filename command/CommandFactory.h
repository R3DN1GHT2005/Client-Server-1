#pragma once
#include "Command.h"
#include <string>
#include <memory>

class CommandFactory{
    public :
    static std::unique_ptr<Command> evaluate(const std::string& comanda, int replyfd);
};