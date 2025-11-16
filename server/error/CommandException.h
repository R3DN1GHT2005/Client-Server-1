#include <stdexcept>
#include <string>
#include <unistd.h>

class CommandException : public std::runtime_error{
    public:
    explicit CommandException(const std::string &msg,int fd) : std::runtime_error(msg){
        std::string error = msg + "\n";
        int lungime = error.length();
        write(fd, &lungime, sizeof(int));
        write(fd, error.c_str(), error.length());
    }
};

class AuthException : public CommandException {
public:
    explicit AuthException(const std::string &msg,int fd) : CommandException(msg,fd) {}
};

class InvalidCommandException : public CommandException {
public:
    explicit InvalidCommandException(const std::string &msg,int fd) : CommandException(msg,fd) {}
};