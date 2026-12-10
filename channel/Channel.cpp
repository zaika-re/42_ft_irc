#include "Channel.hpp"
#include "../client/Client.hpp"

Channel::Channel()
{
    limit_user = 0;
    inviteOnly = false;
    operatorLock = false;
}

Channel::Channel(const std::string &name)
{
    this->name = name;
    limit_user = 0;
    inviteOnly = false;
    operatorLock = false;
}

Channel::Channel(const Channel &other)
{
    *this = other;
}

Channel& Channel::operator=(const Channel &other)
{
    if(this != &other)
    {
        name = other.name;
        topic = other.topic;
        password = other.password;
        limit_user = other.limit_user;
        inviteOnly = other.inviteOnly;
        operatorLock = other.operatorLock;
        client_list = other.client_list;
        operator_list = other.operator_list;
        invite_list = other.invite_list;
    }
    return(*this);
}

Channel::~Channel()
{
    client_list.clear();
    operator_list.clear();
    invite_list.clear();
}

//IS
bool Channel::isOperator(const Client *client) const
{
    if(client != NULL)
    {
        std::vector<Client*>::const_iterator here = std::find(operator_list.begin(), operator_list.end(), client);
        if(here != operator_list.end())
            return true;
    }
    return(false);
}

bool Channel::isInvited(const Client *client) const
{
    if(client != NULL)
    {
        std::vector<Client*>::const_iterator here = std::find(invite_list.begin(), invite_list.end(), client);
        if(here != invite_list.end())
            return true;
    }
    return(false);
}

bool Channel::isInviteOnly() const
{
    return  inviteOnly;
}

bool Channel::isOperatorLock() const
{
    return operatorLock;
}

bool Channel::hasClient(const Client *client) const
{
    if(client != NULL)
    {
        std::vector<Client*>::const_iterator here = std::find(client_list.begin(), client_list.end(), client);
        if(here != client_list.end())
            return true;
    }
    return(false);
}

//ADD & REMOVE
void Channel::addClient(Client *client)
{
    if(client != NULL && !hasClient(client))
        client_list.push_back(client);
}
void Channel::removeClient(Client *client)
{
    if(hasClient(client))
    {
        std::vector<Client*>::iterator here = std::find(client_list.begin(), client_list.end(), client);
        if(here != client_list.end())
            client_list.erase(here);
    }
    removeInvite(client);
    removeOperator(client);
}
void Channel::addOperator(Client *client)
{
    if(client != NULL && !isOperator(client))
        operator_list.push_back(client);
}
void Channel::removeOperator(Client *client)
{
    if(isOperator(client))
    {
        std::vector<Client*>::iterator here = std::find(operator_list.begin(), operator_list.end(), client);
        if(here != operator_list.end())
            operator_list.erase(here);
    }
}
void Channel::addInvite(Client *client)
{
    if(client != NULL && !isInvited(client))
        invite_list.push_back(client);
}
void Channel::removeInvite(Client *client)
{
    if(isInvited(client))
    {
        std::vector<Client*>::iterator here = std::find(invite_list.begin(), invite_list.end(), client);
        if(here != invite_list.end())
            invite_list.erase(here);
    }
}

//GETTER
std::string Channel::getTopic() const
{
    return topic;
}
std::string Channel::getPassword() const
{
    return password;
}
std::string Channel::getName() const
{
    return name;
}
size_t Channel::getClientCount() const
{
    return client_list.size();
}
size_t Channel::getLimitUser() const
{
    return limit_user;
}

std::vector<Client*> Channel::getClientList() const
{
    return client_list;
}

//SETTER
void Channel::setTopic(const std::string &topic)
{
    this->topic = topic;
}
void Channel::setPassword(const std::string &password)
{
    this->password = password;
}
void Channel::setLimitUser(size_t limit)
{
    limit_user = limit;
}
void Channel::setInviteOnly(bool inviteOnly)
{
    this->inviteOnly = inviteOnly;
}
void Channel::setOperatorLock(bool operatorlock)
{
    operatorLock = operatorlock;
}

//BROADCAST
void Channel::broadcast(const std::string &message, Client *exclude)
{
    for(size_t i = 0; i < client_list.size(); i++)
    {
        if(client_list[i] != exclude && client_list[i] != NULL)
        {
            client_list[i]->appendOutBuffer(message);
        }
    }
}
