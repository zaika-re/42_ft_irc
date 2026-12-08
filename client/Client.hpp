#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>

class Client
{
    private:
        std::string nickname;
        std::string username;
        std::string realname;
        std::string hostname;
        std::string buffer_out;
        std::string buffer_in;
        bool _hasPassword;
        bool _isRegistered;
        int fd;
    public:
        Client();
        Client(int fd);
        Client(const Client &other);
        Client &operator=(const Client &other);
        ~Client();

        int getFd() const;
        std::string getNickname() const;
        std::string getUsername() const;
        std::string getRealname() const;
        std::string getHostname() const;
        std::string getOutBuffer() const;
        bool hasPassword() const;
        
        bool isRegistered() const;
        void setRegistered(bool);
        void setNickname(const std::string &nickname);
        void setUsername(const std::string &username);
        void setRealname(const std::string &realname);
        void setHasPassword(bool);
        void appendOutBuffer(const std::string &msg);
};

#endif