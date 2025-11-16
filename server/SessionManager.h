#pragma once
#include <string>

class SessionManager {
public:
    static SessionManager& getInstance();

    bool login(const std::string& username);
    void logout();
    bool isAuthenticated();

private:
    SessionManager() = default;
    ~SessionManager() = default;
    SessionManager(const SessionManager&) = delete;
    SessionManager& operator=(const SessionManager&) = delete;
};