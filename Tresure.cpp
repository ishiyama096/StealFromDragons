#include "Treasure.h"

Tresure tresure[MAXTRESURE];
int FoundNum = 0;

void Tresure::setNum(int num)
{
	Number = num;
}
void Tresure::setScore(int num,int type,int price)
{
	TresureScore = num;
	Type = type;
	Price = price;
}
int Tresure::getNum()
{
	return Number;
}
int Tresure::getScore()
{
	return TresureScore;
}
int Tresure::getType()
{
	return Type;
}
int  Tresure::getPrice()
{
	return Price;
}

void TresureSet()
{
	for (int i = 0; i < MAXTRESURE; i++)
	{
		tresure[i].setNum(i + 1);
	}
	tresure[0].setScore(500,0 ,1);
	tresure[1].setScore(3000, 1, 2);
	tresure[2].setScore(1500, 1, 3);
	tresure[3].setScore(2000, 1, 2);
}

void TresureScore(int Have)
{
	Score += tresure[HaveTreasure[Have]].getScore();
}