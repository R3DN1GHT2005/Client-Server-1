#include "Logger.h"
#include <fstream>
#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <chrono>
#include <ctime>


 Logger& Logger::getInstance()
{
 static Logger a;
 return a;
}

Logger::Logger()
{
    filefd = open(file.c_str(), O_WRONLY | O_CREAT);
    
}

Logger::~Logger()
{
    close(filefd);
}

std::string Logger::GetTime()
{
    std::time_t t = std::time(nullptr);
    std::tm *tm = std::localtime(&t);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
    return std::string(buf);
}

void Logger::WriteInfo(const std::string &mesaj)
{
    std::string time=GetTime();
    std::string raspuns=mesaj+" "+time+" \n";
    write(filefd,raspuns.c_str(),raspuns.length());
}

void Logger::WriteWarning(const std::string& mesaj)
{
      std::string time=GetTime();
    std::string raspuns=mesaj+" "+time+" \n";
    write(filefd,raspuns.c_str(),raspuns.length());
}



void Logger::WriteError(const std::string& mesaj)
{
      std::string time=GetTime();
    std::string raspuns=mesaj+" "+time+" \n";
    write(filefd,raspuns.c_str(),raspuns.length());
}