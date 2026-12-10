#ifndef CHANNEL_HPP
#define CHANNEL_HPP

class Client;

#include <string>
#include <vector>

class Channel
{
    private:

    std::string name;
    std::string password;
    std::string topic;
    size_t limit_user;
    bool inviteOnly;
    bool operatorLock;
    std::vector<Client*> client_list;
    std::vector<Client*> operator_list;
    std::vector<Client*> invite_list;

    public:
    Channel();
    Channel(const std::string &name);
    Channel(const Channel &other);
    Channel &operator=(const Channel &other);
    ~Channel();

    void addClient(Client *client);
    void removeClient(Client *client);
    void addOperator(Client *client);
    void removeOperator(Client *client);
    void addInvite(Client *client);
    void removeInvite(Client *client);

    void broadcast(const std::string &message, Client *exclude = NULL);
    
    //BOOLEAN
    bool isOperator(const Client *client) const;
    bool isInvited(const Client *client) const; 
    bool isInviteOnly() const; 
    bool isOperatorLock() const;
    bool hasClient(const Client *client) const; 
    
    //GETTER
    std::vector<Client*> getClientList() const;
    std::string getTopic() const;
    std::string getPassword() const;
    std::string getName() const;
    size_t getClientCount() const;
    size_t getLimitUser() const;
    
    //SETTER
    void setTopic(const std::string &topic); 
    void setPassword(const std::string &password); 
    void setLimitUser(size_t limit);
    void setInviteOnly(bool inviteOnly); 
    void setOperatorLock(bool operatorlock);




    

};

#endif