#pragma once
#include "InGame.h"
#include "project.h"
#include "Treasure.h"

extern int ShopStock[8];
extern int BuyCard;
extern int LookShop;
extern int LookSell[2];
extern int ShopTresureHandle[255];

enum ShopState
{
	Standby,
	Buy,
	Sell
};

extern ShopState shopState;

void ShopSet();
void UseShop();
void ShopBuy();
void ShopSell();