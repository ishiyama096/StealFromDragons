#pragma once
#include "InGame.h"

#ifndef Tresure_h
#define Tresure_h

const int MAXTRESURE = 4;
extern int FoundNum;

class Tresure
{
public:
	void setNum(int num);
	void setScore(int num,int type ,int price);
	int  getNum();
	int  getPrice();
	int getScore();
	int getType();
private:
	int Number;
	int TresureScore;
	int Type;
	int Price;
};
extern Tresure tresure[MAXTRESURE];

void TresureSet();
void TresureScore(int Have);


#endif
