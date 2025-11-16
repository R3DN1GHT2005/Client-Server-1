#include "LoginCommand.h"
#include "../server/SessionManager.h"
#include "../server/error/CommandException.h"
#include <string>
#include <cstring>
#include <unistd.h>
#include <cstdio>

LoginCommand::LoginCommand(int replyfd1, const std::string& name1)
    : replyfd(replyfd1), name(name1)
{
}

int LoginCommand::cautauser(const std::string& name)
{
    char usernamefile[248];
    FILE *f = fopen("database/users.txt", "r");
    if (!f) return 0;
    
    while (fgets(usernamefile, sizeof(usernamefile), f)){
        usernamefile[strcspn(usernamefile, "\n")] = '\0';
        if (strcmp(usernamefile, name.c_str()) == 0){
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void LoginCommand::execute()
{   
    if (cautauser(name) == 0)
    {
        throw AuthException("User not found!", replyfd);
    }
    if (!SessionManager::getInstance().login(name)) {
        throw AuthException("Someone is already logged in!", replyfd);
    }
    
    std::string raspuns = name + " logged in server!\n";
    int lungime = raspuns.length();
    write(replyfd, &lungime, sizeof(int));
    write(replyfd, raspuns.c_str(), raspuns.length());
}