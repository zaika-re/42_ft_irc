#ifndef COMMANDHANDLER_HPP
#define COMMANDHANDLER_HPP

#include <string>
#include <vector>
#include <map>
#include "../channel/Channel.hpp"
#include "../client/Client.hpp"

typedef std::map<int, Client*> Clientmap;
typedef std::map<std::string, Channel*> Channelmap;

class CommandHandler
{
    private:
        std::string serverPassword;
        std::string serverName;
        Clientmap &clients;
        Channelmap &channels;

        void cmdPass(Client *client, const std::vector<std::string> &params);
        void cmdNick(Client *client, const std::vector<std::string> &params);
        void cmdUser(Client *client, const std::vector<std::string> &params);
        void cmdPing(Client *client, const std::vector<std::string> &params);
        void cmdQuit(Client *client, const std::vector<std::string> &params);
        void cmdJoin(Client *client, const std::vector<std::string> &params);
        void cmdPart(Client *client, const std::vector<std::string> &params);
        void cmdPrivmsg(Client *client, const std::vector<std::string> &params);
        void cmdKick(Client *client, const std::vector<std::string> &params);
        void cmdInvite(Client *client, const std::vector<std::string> &params);
        void cmdTopic(Client *client, const std::vector<std::string> &params);
        void cmdMode(Client *client, const std::vector<std::string> &params);

    public:
        
        CommandHandler(const std::string &password, Clientmap &client, Channelmap &channel);
        ~CommandHandler();

        void handleCommand(Client *client, std::string &command ,const std::vector<std::string> &params);
        void removeClientFromAllChannels(Client *client);
};

#endif