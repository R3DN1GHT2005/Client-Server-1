#!/bin/bash

echo "Compiling server..."
g++ -std=c++17 -Wall -o serverexe \
  server/server.cpp \
  server/SessionManager.cpp \
  server/save/Logger.cpp \
  command/CommandFactory.cpp \
  command/LoginCommand.cpp \
  command/LogoutCommand.cpp \
  command/QuitCommand.cpp \
  command/GetLoggedUsersCommand.cpp \
  command/GetProcInfoCommand.cpp \
  command/UnknowCommand.cpp \
  -I.

if [ $? -eq 0 ]; then
    echo "Server compiled"
else
    echo "Server didn't compilation"
    exit 1
fi

g++ -std=c++17 -Wall -o clientexe client/client.cpp -I.

if [ $? -eq 0 ]; then
    echo "Client compiled successfully" 
else
    echo "Client compilation failed"
    exit 1
fi

echo "  ./serverexe  (in one terminal)"
echo "  ./clientexe  (in another terminal)"
