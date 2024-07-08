#include "ApexLegend.h"
bool isPlaying = false;
int memberCount = 0;
int ApexLegend::s_id = 0;

ApexLegend::ApexLegend()
{
	srand(memberCount);
	id = rand();
	s_id = rand() * memberCount;
	memberCount++;
	cout << "[" << s_id << "] 레전드 참가. 남은 참가 가능 인원 : " << MaxCapacity - memberCount << endl;
}

void ApexLegend::CheckEndMatch()
{
	if (isPlaying && memberCount <= 1)
	{
		isPlaying = false;
		cout << "게임이 종료되었습니다." << endl;
	}
}

ApexLegend::~ApexLegend()
{
	memberCount--;
	cout << "[" << id << "] 레전드 탈퇴. ";
	if(!isPlaying)
		cout << "남은 참가 가능 인원 : " << MaxCapacity - memberCount << endl;
	else
		cout << "남은 인원 : " << memberCount << endl;
	CheckEndMatch();
}

ApexLegend* ApexLegend::newPlayer()
{
	if (memberCount >= MaxCapacity)
	{
		cout << "레전드 참가 실패. 인원 초과." << endl;
		return nullptr;
	}
	return new ApexLegend();
}

void ApexLegend::FightPlayers(ApexLegend* p1, ApexLegend* p2)
{
	if (!isPlaying)
	{
		cout << "아직 게임중이 아닙니다." << endl;
		return;
	}
	if (p1->id > p2->id)
	{
		cout << "[" << p1->id << "] 님이 [" << p2->id << "] 님을 처치하였습니다." << endl;
		delete(p2);
	}
	else
	{
		cout << "[" << p2->id << "] 님이 [" << p1->id << "] 님을 처치하였습니다." << endl;
		delete(p1);
	}
}

void ApexLegend::PlayGame()
{
	
	if (isPlaying)
	{
		cout << "이미 게임이 진행중입니다." << endl;
		return;
	}
	cout << "현재 인원 : " << memberCount;
	if (MaxCapacity > memberCount)
	{
		cout << ", 필요한 인원이 모이지 않았습니다. 게임 시작까지 남은 인원 : " << MaxCapacity - memberCount << endl;
	}
	else
	{
		cout << ", 게임 시작." << endl;
		isPlaying = true;
	}
}

int ApexLegend::GetMemberCount()
{
	return memberCount;
}
