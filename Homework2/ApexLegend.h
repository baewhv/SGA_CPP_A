#pragma once
#include <string>
#include <iostream>

using namespace std;

const int MaxCapacity = 5;
extern int memberCount;
extern bool isPlaying;



class ApexLegend
{
private:
	int id;
	static int s_id;
	ApexLegend();
	void CheckEndMatch();

public:

	~ApexLegend();
	static ApexLegend* newPlayer();
	static void FightPlayers(ApexLegend* p1, ApexLegend* p2);
	static void PlayGame();
	static int GetMemberCount();
};