#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string>
#include <cstring>

#include "../command/CommandFactory.h"
#include  "../server/SessionManager.h"
#include "../server/save/Logger.h"
#include "../server/error/CommandException.h"

bool quit = false;
int main()
{
Logger& logger = Logger::getInstance();
logger.WriteInfo("Server started");

while (!quit)
{
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int fdclient = open("client/comanda", O_RDONLY);
    ssize_t n = read(fdclient, buffer, sizeof(buffer) - 1);
    close(fdclient);

    buffer[n] = '\0';
    std::string mesaj(buffer);
    
    logger.WriteInfo("Received: " + mesaj);
    
    int pipefd[2];
    if (pipe(pipefd) == -1)
    {
        logger.WriteError("Error at making the pipe");
        exit(2);
    }
    
    int sc[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sc) == -1)
   {
    logger.WriteError("Error at socketpair!");
    exit(2);
   }
   
   pid_t proces;
   if ((proces = fork()) == -1)
   {
    logger.WriteError("Error at fork!");
    exit(2);
   }


   if (proces == 0)
   {    
     close(pipefd[1]);
     close(sc[1]);
     char copilmesaj[1024];
     ssize_t n=read(pipefd[0],copilmesaj,sizeof(copilmesaj));
     close(pipefd[0]);
     copilmesaj[n]='\0';
     std::string comanda(copilmesaj);

      auto cmd=CommandFactory::evaluate(comanda,sc[0]);
     if (cmd)
     {
      try {
              cmd->execute();
           } 
          catch (const CommandException& e) {
                   Logger::getInstance().WriteError("Command error: " + std::string(e.what()));
               }
     }
     else {
      Logger::getInstance().WriteWarning("Invalid command received: " + comanda);
      throw InvalidCommandException("Error at creating the object comand!",sc[0]);
     }
        close(sc[0]);
        exit(3);
   }
   else{
        close(pipefd[0]);
        close(sc[0]);
        write(pipefd[1], mesaj.c_str(), mesaj.length());
        close(pipefd[1]);

        int lungime = 0;
        ssize_t bytes_read = read(sc[1], &lungime, sizeof(int));
        
        if (bytes_read == sizeof(int)) {
            char* raspuns_buffer = new char[lungime + 1];
            memset(raspuns_buffer, 0, lungime + 1);
            
            ssize_t n = read(sc[1], raspuns_buffer, lungime);
            raspuns_buffer[n] = '\0';
            
            if (std::strcmp(raspuns_buffer, "Quitting!\n") == 0) {
                logger.WriteInfo("Server shutting down");
                quit = true;
            }
            
            int raspunsfd = open("server/comanda", O_WRONLY);
            write(raspunsfd, &lungime, sizeof(int));
            if (write(raspunsfd, raspuns_buffer, lungime) == -1)
            {
                logger.WriteError("Failed to write response to client");
                exit(1);
            }
            close(raspunsfd);
            
            delete[] raspuns_buffer;
        }
        close(sc[1]);
   }
}
logger.WriteInfo("Server stopped");
return 0;
}