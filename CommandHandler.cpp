#include "CommandHandler.hpp"

CommandHandler::CommandHandler(const std::string &password, Clientmap &client, Channelmap &channel) : serverPassword(password), serverName("ircserv"), clients(client), channels(channel)
{
}
CommandHandler::~CommandHandler(){}

// HELPER FUNCTIONS
void CommandHandler::error(const std::string &code, Client *client, const std::string &err_msg)
{
    std::string nick = client->getNickname().empty() ? "*" : client->getNickname();
    client->appendOutBuffer(":" + serverName + " " + code + " " + nick + " " + err_msg + "\r\n");
}

bool CommandHandler::isValidNickName(const std::string &nick)
{
    if(nick.empty() || nick.length() > 9)
        return false;
    if(std::isdigit(static_cast<unsigned char>(nick[0]))|| nick[0] == '&'|| nick[0] == '-' || nick[0] == '#' || nick[0] == ':')
        return false;
    if(nick.find_first_of(" ,*?!@.") != std::string::npos)
        return false;
    for (size_t i = 0; i < nick.length(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(nick[i]);
        if (c < 32 || c == 127)
            return false;
    }
    return true;
}

void CommandHandler::broadcastToSharedChannels(Client *client, const std::string &msg)
{

    std::set<Client*> recipients;

    for (Channelmap::iterator it = channels.begin(); it != channels.end(); ++it)
    {

        Channel *channel = it->second;

        if (channel->hasClient(client))
        {
            const std::vector<Client*> &client_list = channel->getClientList();
            for(std::vector<Client*>::const_iterator member = client_list.begin(); member != client_list.end(); member++)
            {
                if(*member != client)
                    recipients.insert(*member);
            }
        }
    }
    for(std::set<Client*>::iterator itSet = recipients.begin(); itSet != recipients.end(); itSet++) 
        (*itSet)->appendOutBuffer(msg);
    return;
}

void CommandHandler::tryRegister(Client *client)
{
    if(!client->isRegistered() && client->getHasPassword() && !client->getNickname().empty() && !client->getUsername().empty())
    {
        client->setRegistered(true);
        client->appendOutBuffer(":" + serverName + " 001 " + client->getNickname() + " :Welcome to the Internet Relay Network " + client->getNickname() + "!" + client->getUsername() + "@" + client->getHostname() + "\r\n");
        client->appendOutBuffer(":" + serverName + " 002 " + client->getNickname() + " :Your host is " + serverName + ", running version 1.0\r\n");
        client->appendOutBuffer(":" + serverName + " 003 " + client->getNickname() + " :This server was created on " + __DATE__ + "\r\n");
        client->appendOutBuffer(":" + serverName + " 004 " + client->getNickname() + " " + serverName + " 1.0 o\r\n");

    }
}

//HANDLER FUNCTIONS
void CommandHandler::handleCommand(Client *client, const std::string &command ,const std::vector<std::string> &params)
{
    if(client != NULL)
    {
        if(!client->isRegistered() && (command != "PASS" && command != "NICK" && command != "USER" && command != "PING" && command != "QUIT"))
        {
            error("451", client, ":You have not registered");
            return;
        }
        std::string commands[12] = {"PASS", "NICK", "USER", "PING", "QUIT", "JOIN", "PART", "PRIVMSG", "KICK", "INVITE", "TOPIC", "MODE"};
        cmdFunc cmdFuncs[12] = {&CommandHandler::cmdPass, &CommandHandler::cmdNick, &CommandHandler::cmdUser, &CommandHandler::cmdPing, &CommandHandler::cmdQuit, &CommandHandler::cmdJoin, &CommandHandler::cmdPart, &CommandHandler::cmdPrivmsg, &CommandHandler::cmdKick, &CommandHandler::cmdInvite, &CommandHandler::cmdTopic, &CommandHandler::cmdMode};
        for(int i = 0; i < 12; i++)
        {
            if(command == commands[i])
            {
                (this->*cmdFuncs[i])(client, params);
                return;
            }
        }
        error("421", client, command + " :Unknown command");
    }
}
void CommandHandler::removeClientFromAllChannels(Client *client)
{
    Channelmap::iterator it = channels.begin();
    while (it != channels.end())
    {
        Channel *channel = it->second;

        if (channel->hasClient(client))
        {
            channel->removeClient(client);
            if (channel->getClientCount() == 0)
            {
                delete channel;
                channels.erase(it++);
                continue;
            }
        }
        ++it;
    }
}

//COMMANDS
void CommandHandler::cmdPass(Client *client, const std::vector<std::string> &params)
{
    if(client->isRegistered())
    {
        error("462", client, ":You may not reregister");
        return;
    }
    else if(params.empty())
    {
        error("461", client, "PASS :Not enough parameters");
        return;
    }
    else if(params[0] != serverPassword)
    {
        client->setHasPassword(false);
        error("464", client, ":Password incorrect");
        return;
    }
    client->setHasPassword(true);
    return;
}
void CommandHandler::cmdNick(Client *client, const std::vector<std::string> &params)
{
    if(params.empty() || params[0].empty())
    {
        error("431", client, ":No nickname given");
        return;
    }
    else if(!isValidNickName(params[0]))
    {
        error("432", client, params[0] + " :Erroneous nickname");
        return;
    }
    Clientmap::iterator it = clients.begin();
    for(; it != clients.end(); ++it)
    {
        if(it->second != client && it->second->getNickname() == params[0])
        {
            error("433", client, params[0] + " :Nickname is already in use");
            return;
        }
    }
    std::string oldNick = client->getNickname();
    std::string newNick = params[0];
    if (client->isRegistered())
    {
        std::string nickMsg = ":" + oldNick + "!" + client->getUsername() + "@" + client->getHostname() + " NICK :" + newNick + "\r\n";
        client->appendOutBuffer(":" + oldNick + "!" + client->getUsername() + "@" + client->getHostname() + " NICK :" + newNick + "\r\n");
        broadcastToSharedChannels(client, nickMsg);
        client->setNickname(newNick);
    }
    else 
    {   
        client->setNickname(newNick);
        tryRegister(client);   
    }
    return;
}

void CommandHandler::cmdUser(Client *client, const std::vector<std::string> &params)
{
    if(client->isRegistered())
    {
        error("462", client, ":You may not reregister");
        return ;
    }
    else if(params.size() < 4 || params[0].empty())
    {
        error("461", client, "USER :Not enough parameters");
        return ;
    }
    client->setUsername(params[0]);
    if (client->getHostname().empty())
        client->setHostname(params[2]);
    client->setRealname(params[3]);
    tryRegister(client);
}

void CommandHandler::cmdPing(Client *client, const std::vector<std::string> &params)
{
    if(params.empty() || params[0].empty())
    {
        error("409", client, ":No origin specified");
        return;
    }
    client->appendOutBuffer(":" + serverName + " PONG " + serverName + " :" + params[0] + "\r\n");
    return ;
}
void CommandHandler::cmdQuit(Client *client, const std::vector<std::string> &params)
{
    std::string reason = params.empty() ? "Client Quit" : params[0];
    client->appendOutBuffer("ERROR :Closing Link: " + client->getHostname() + " (" + reason + ")\r\n");
    broadcastToSharedChannels(client, ":" + client->getNickname() + "!" + client->getUsername() + "@" + client->getHostname() + " QUIT :" + reason + "\r\n");
    removeClientFromAllChannels(client);
    client->setDisconnected(true);
}

void CommandHandler::cmdJoin(Client *client, const std::vector<std::string> &params)
{
    
}
void CommandHandler::cmdPart(Client *client, const std::vector<std::string> &params)
{
    
}
void CommandHandler::cmdPrivmsg(Client *client, const std::vector<std::string> &params)
{   
}
void CommandHandler::cmdKick(Client *client, const std::vector<std::string> &params)
{
}
void CommandHandler::cmdInvite(Client *client, const std::vector<std::string> &params)
{
}
void CommandHandler::cmdTopic(Client *client, const std::vector<std::string> &params)
{
}
void CommandHandler::cmdMode(Client *client, const std::vector<std::string> &params)
{
}   


