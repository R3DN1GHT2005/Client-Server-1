#include "CommandFactory.h"
#include "GetLoggedUsersCommand.h"
#include "GetProcInfoCommand.h"
#include "UnknowCommand.h"
#include "LoginCommand.h"
#include "LogoutCommand.h"
#include "QuitCommand.h"
#include <memory>
#include <string>

std::unique_ptr<Command> CommandFactory::evaluate(const std::string& command, int replyfd)
{ 
  if (command.find("get-logged-users") != std::string::npos)
  {
    return std::make_unique<GetLoggedUsersCommand>(replyfd);
  }
  else if (command.find("get-proc-info : ") != std::string::npos)
  { 
    size_t pos = command.find("get-proc-info : ") + 16; 
    std::string cod = command.substr(pos);
    size_t end = cod.find_first_of(" \n");
    cod = cod.substr(0, end);
    return std::make_unique<GetProcInfoCommand>(replyfd, cod);
  }
  else if (command.find("login : ") != std::string::npos)
  { 
    size_t pos = command.find("login : ") + 8; 
    std::string username = command.substr(pos);
    size_t end = username.find('\n');
    username = username.substr(0, end);
    return std::make_unique<LoginCommand>(replyfd, username);
  }
  else if (command.find("logout") != std::string::npos)
  {
    return std::make_unique<LogoutCommand>(replyfd);
  }
  else if (command.find("quit") != std::string::npos)
  {
    return std::make_unique<QuitCommand>(replyfd);
  }
  else return std::make_unique<UnknowCommand>(replyfd);

}