#include "Client.hpp"

Client::Client()
{
    fd = -1;
    hostname = "localhost";
    _hasPassword = false;
    _isRegistered = false;
}

Client::Client(int fd): fd(fd)
{
    hostname = "localhost";
    _hasPassword = false;
    _isRegistered = false;
}

Client::Client(const Client &other)
{
    *this = other;
}

Client& Client::operator=(const Client &other)
{
    if(this != &other)
    {
        fd = other.fd;
        hostname = other.hostname;
        username = other.username;
        nickname = other.nickname;
        realname = other.realname;
        buffer_in = other.buffer_in;
        buffer_out = other.buffer_out;
        _hasPassword = other._hasPassword;
        _isRegistered = other._isRegistered;
    }
    return(*this);
    
}

Client::~Client(){}

void Client::setNickname(const std::string &nickname)
{
    this->nickname = nickname;
}

void Client::setUsername(const std::string &username)
{
    this->username = username;
}

void Client::setRealname(const std::string &realname)
{
    this->realname = realname;
}

void Client::setHasPassword(bool val)
{
    _hasPassword = val;
}

void Client::appendOutBuffer(const std::string &msg)
{
    buffer_out += msg;
}

int Client::getFd() const
{
    return(fd);
}

std::string Client::getNickname() const
{
    return nickname;
}

std::string Client::getUsername() const
{
    return username;
}

std::string Client::getRealname() const
{
    return realname;
}

std::string Client::getHostname() const
{
    return hostname;
}

std::string Client::getOutBuffer() const
{
    return buffer_out;
}

bool Client::hasPassword() const
{
    return _hasPassword;
}

bool Client::isRegistered() const
{
    return _isRegistered;
}

void Client::setRegistered(bool val)
{
    _isRegistered = val;
}

