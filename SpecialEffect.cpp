#include "SpecialEffect.h"

void RandomPosition()
{
	int next = 1;
	for (int i = 0; i < next; i++)
	{
		PlayerPiece[0] = GetRand(MAPMAXHorizontal - 1);
		PlayerPiece[1] = GetRand(MAPMAXVertical - 1);
		if (Map[PlayerPiece[1]][PlayerPiece[0]] == 1 || Map[PlayerPiece[1]][PlayerPiece[0]] == 0)
		{
			next += 1;
		}
	}
}
void RandomTresore(int type)
{
	int searcher = 0;
	int RandTresure = GetRand(MAXTRESURE - 1);
	int rand = GetRand(1);
	if (type >= 1 || rand == 1)
	{
		FoundNum += 1;
		while (tresure[RandTresure].getType() != type)
		{
			RandTresure = GetRand(MAXTRESURE - 1);
		}
		phase = GetTresure;
		while (HaveTreasure[searcher] != 100)
		{
			searcher += 1;
		}
		HaveTreasure[searcher] = RandTresure;
	}

}
void GetCard(int num)
{
	card[num].setLeave(1);
}