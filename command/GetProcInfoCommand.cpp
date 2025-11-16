#include "GetProcInfoCommand.h"
#include "../server/SessionManager.h"
#include "../server/error/CommandException.h"
#include <string>
#include <cstring>
#include <unistd.h>
#include <cstdio>

GetProcInfoCommand::GetProcInfoCommand(int replyfd1, const std::string& nr)
    : replyfd(replyfd1), nrproces(nr)
{
}

void GetProcInfoCommand::execute()
{
    if (!SessionManager::getInstance().isAuthenticated()) {
        throw AuthException("You need to login!",replyfd);
        return;
    }

    std::string cale = "/proc/" + nrproces + "/status";
    FILE *f = fopen(cale.c_str(), "r");
    std::string raspuns;
    
    if (f)
    {
        char line[256];
        while(fgets(line, sizeof(line), f)){
            if (strncmp(line, "Name:", 5) == 0 ||
                strncmp(line, "State:", 6) == 0 ||
                strncmp(line, "PPid:", 5) == 0 ||
                strncmp(line, "Uid:", 4) == 0 ||
                strncmp(line, "VmSize:", 7) == 0) {
                raspuns += line;
            }
        }
        fclose(f);
    }
    
    if (raspuns.empty())
    {
       throw InvalidCommandException("Error: the pid doesn't exist!",replyfd);
    }
    else {
        int lungime = raspuns.length();
        write(replyfd, &lungime, sizeof(int));
        write(replyfd, raspuns.c_str(), raspuns.length());
    }
}