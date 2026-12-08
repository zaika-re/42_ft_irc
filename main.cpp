#include <iostream>
#include "client/Client.hpp"
#include "channel/Channel.hpp"

// main de test pour vérifier le fonctionnement des classes Client et Channel
int main(void)
{
	Client alice(4);
	alice.setNickname("alice");
	alice.setUsername("alice_u");
	alice.setRealname("Alice Smith");

	Client bob(5);
	bob.setNickname("bob");
	bob.setUsername("bob_u");
	bob.setRealname("Bob Jones");

	Channel chan("#42paris");
	chan.setTopic("Bienvenue sur ft_irc");

	chan.addClient(&alice);
	chan.addOperator(&alice);
	chan.addClient(&bob);

	std::cout << "Salon : " << chan.getName() << std::endl;
	std::cout << "Membres : " << chan.getClientCount() << std::endl;
	std::cout << "Alice op : " << chan.isOperator(&alice) << std::endl;
	std::cout << "Bob op : " << chan.isOperator(&bob) << std::endl;

	chan.broadcast(":alice!alice_u@localhost PRIVMSG #42paris :Salut tout le monde\r\n", &alice);

	std::cout << "Buffer Alice (exclu) : [" << alice.getOutBuffer() << "]" << std::endl;
	std::cout << "Buffer Bob (recu) : [" << bob.getOutBuffer() << "]" << std::endl;

	chan.removeClient(&alice);
	std::cout << "Alice encore op apres depart : " << chan.isOperator(&alice) << std::endl;

	return (0);
}