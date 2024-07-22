#pragma once


enum TILES {
	none = 0,
	road = 1,
	wall = 2,
	home = 3,
	stone = 4,
	hstone = 5,
	coin = 6
};

enum OJB_TYPE {
	Character = 0,
	Stone = 1
};


TILES tileData[10][10] = {
	{wall,wall,wall,wall,road,wall,wall,wall,wall,wall},
	{wall,road,road,road,road,road,road,road,road,wall},
	{wall,road,road,road,road,road,road,road,road,wall},
	{road,road,road,road,wall,road,road,road,road,wall},
	{wall,road,wall,wall,wall,wall,wall,wall,road,wall},
	{wall,road,road,road,road,road,road,road,road,wall},
	{wall,road,wall,wall,wall,wall,wall,wall,road,wall},
	{wall,road,road,road,road,road,road,road,road,wall},
	{wall,home,road,home,road,none,road,road,road,wall},
	{wall,wall,wall,wall,road,wall,wall,wall,wall,wall}
};

int objData[][2] = {
	{1,2},
	{7,3},
	{8,4},
	{5,4}
};