#include "SessionManager.h"
#include "unistd.h"
#include "fcntl.h"
#include <cstring>
#include <cstdio>

SessionManager& SessionManager::getInstance() {
    static SessionManager inst;
    return inst;
}

bool SessionManager::login(const std::string& username) {
    int sesiunefd = open("database/sesiune.txt", O_RDWR | O_CREAT, 0666);
    if (sesiunefd == -1) return false;
    
    char buffer[256];
    ssize_t n = read(sesiunefd, buffer, sizeof(buffer));
    if (n > 0) {
        close(sesiunefd);
        return false;
    }
    lseek(sesiunefd, 0, SEEK_SET);
    ftruncate(sesiunefd, 0);
    write(sesiunefd, username.c_str(), username.length());
    close(sesiunefd);
    return true;
}

void SessionManager::logout() {
    int sesiunefd = open("database/sesiune.txt", O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (sesiunefd != -1) {
        close(sesiunefd);
    }
}

bool SessionManager::isAuthenticated() {
    int sesiunefd = open("database/sesiune.txt", O_RDONLY);
    if (sesiunefd == -1) return false;
    
    char buffer[256];
    memset(buffer, 0, sizeof(buffer));
    ssize_t n = read(sesiunefd, buffer, sizeof(buffer));
    close(sesiunefd);
    
    if (n>0) return true;
    else return false;
}