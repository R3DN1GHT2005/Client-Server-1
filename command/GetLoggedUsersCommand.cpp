
#include "GetLoggedUsersCommand.h"
#include "../server/SessionManager.h"
#include "../server/error/CommandException.h"
#include <unistd.h>
#include <string>
#include <cstring>
#include <sstream>
#include <utmp.h>
#include <time.h>

GetLoggedUsersCommand::GetLoggedUsersCommand(int replyfd1)
    : replyfd(replyfd1)
{
}

void GetLoggedUsersCommand::execute()
{
    if (!SessionManager::getInstance().isAuthenticated()) {
        throw AuthException("You need to log in!",replyfd);
        return;
    }

    struct utmp *data;
    setutent();
    std::ostringstream oss;
    
    while((data = getutent()) != NULL){
        if (data->ut_type == USER_PROCESS)
        {
            char user[sizeof(data->ut_user) + 1] = {0};
            char host[sizeof(data->ut_host) + 1] = {0};
            memcpy(user, data->ut_user, sizeof(data->ut_user));
            memcpy(host, data->ut_host, sizeof(data->ut_host));
            time_t login_time = data->ut_tv.tv_sec;
            char time_str[64];
            strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&login_time));
            
            oss << user << " " << host << " " << time_str << "\n";
        }
    }
    endutent();
    
    std::string raspuns = oss.str();
    int lungime = raspuns.length();
    write(replyfd, &lungime, sizeof(int));
    write(replyfd, raspuns.c_str(), raspuns.length());
}