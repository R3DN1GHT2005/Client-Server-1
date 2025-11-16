#include <iostream>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <string>
#include <cstring>
#include <errno.h>

int main()
{      
    bool quit = false;

    if (mkfifo("client/comanda",0666)==-1 && errno!=EEXIST)
    {
        std::perror("Error at creating client fifo!");
        exit(1);
    }

    if (mkfifo("server/comanda",0666)==-1 && errno !=EEXIST)
    {
        std::perror("Error at creating server fifo!");
        exit(1);
    }

    while (!quit)
    {
        std::string mesaj;
        std::string line;
        if (!std::getline(std::cin, line))
        {
            std::perror("Error at reading from keyboard!");
            exit(1);
        }
        mesaj = line;

        int fdclient = open("client/comanda", O_WRONLY);
        if (write(fdclient, mesaj.c_str(), mesaj.length()) == -1)
        {
            std::perror("Error at writing in fifo client");
            exit(1);
        }
        close(fdclient);

        int fdserver = open("server/comanda", O_RDONLY);
        
        int lungime = 0;
        ssize_t bytes_read = read(fdserver, &lungime, sizeof(int));
        
        if (bytes_read == sizeof(int)) {
            char* buffer = new char[lungime + 1];
            memset(buffer, 0, lungime + 1);
            
            ssize_t n = read(fdserver, buffer, lungime);
            buffer[n] = '\0';
            
            std::string raspuns(buffer);
            
            if (std::strcmp(buffer, "Quitting!\n") == 0)
            {
                quit=true;
                std::cout<<"Closing..."<<std::endl;
                sleep(1);
            }
            else {
                std::cout << raspuns;
            }
            
            delete[] buffer;
        }
        close(fdserver);
    }
    unlink("server/comanda");
    unlink("client/comanda");
	return 0;
}