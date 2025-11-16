#pragma once
#include <string>

class Logger{
    public:

    static Logger& getInstance();
    void WriteInfo(const std::string& msg);
    void WriteWarning(const std::string& msg);
    void WriteError(const std::string& msg);
    
    private:

    Logger();
    ~Logger();
    Logger(const Logger&)=delete;
    Logger& operator=(const Logger&) = delete;
    std::string GetTime();

    std::string file="database/history.txt";
    int filefd=-1;
    
};