#include "ApexLegend.h"
#include<stack>

#include <list>
#include<queue>
using namespace std;



int main()
{
	ApexLegend* player1 = ApexLegend::newPlayer();
	ApexLegend* player2 = ApexLegend::newPlayer();
	ApexLegend* player3 = ApexLegend::newPlayer();
	ApexLegend::PlayGame();
	delete(player3);
	player3 = nullptr;
	ApexLegend::FightPlayers(player1, player2);
	delete(player2);
	player2 = nullptr;
	delete(player1);
	player1 = nullptr;
	ApexLegend* players[5];
	//queue<ApexLegend*> players;
	for (int i = 0; i < sizeof(players)/ sizeof(ApexLegend); i++)
	//for (int i = 0; i < 5; i++)
	{
		players[i] = ApexLegend::newPlayer();
		//players.push(ApexLegend::newPlayer());
	}
	ApexLegend::PlayGame();
	//delete(players[0]);
	//delete(players[1]);
	//delete(players[2]);
	//ApexLegend::FightPlayers(players[3], players[4]);
}