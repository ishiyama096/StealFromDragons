#include "Shop.h"
int ShopStock[8]{0,0,0,0,1,3,4,6};
int ShopTresureHandle[255];
int BuyCard = 0;
int LookShop;
int LookSell[2]{ 0,0 };
ShopState shopState;

//ショップの初期化
void ShopSet()
{
	int Newcard = 0;
	for (int i = 0; i < 4; i++)
	{
		DeleteGraph(ShopCardHandle[i]);
		Newcard = GetRand(ExpansionCard);
		if (Newcard == 0)
		{
			ShopStock[i] = 0;
		}
		else if (Newcard == 1)
		{
			ShopStock[i] = 5;
		}
		else if (Newcard == 2)
		{
			ShopStock[i] = 7;
		}
		else if (Newcard == 3)
		{
			ShopStock[i] = 2;
		}
		else
		{
			ShopStock[i] = Newcard + 4;
		}
		ShopCardHandle[i] = LoadGraph(PathName[ShopStock[i] + 1]);
	}
	ShopCardHandle[4] = LoadGraph(PathName[2]);
	ShopCardHandle[5] = LoadGraph(PathName[4]);
	ShopCardHandle[6] = LoadGraph(PathName[5]);
	ShopCardHandle[7] = LoadGraph(PathName[7]);
}

//ショップの使用
void UseShop()
{
	switch (shopState)
	{
	case Standby:
		if (MousePosition(1000, 1650, 340, 550) && ClickOperation())
		{
			shopState = Buy;
		}
		else if (MousePosition(1000, 1650, 640, 850) && ClickOperation())
		{
			shopState = Sell;
			for (int i = 0; i < FoundNum; i++)
			{
				ShopTresureHandle[i] = LoadGraph(PathName[HaveTreasure[i] + CardVariation + 1]);
			}
		}
		break;
	case Buy:
		ShopBuy();
		break;
	case Sell:
		ShopSell();
		break;
	}
	if (MousePosition(1700, 1850, 50, 200) && ClickOperation())
	{
		phase = ChoiceCard;
	}
}

//カードを買う処理
void ShopBuy()
{
	if (MousePosition(1700, 1850, 50, 200) && ClickOperation())
	{
		phase = ChoiceCard;
	}
	for (int i = 0; i < 4; i++)
	{
		if (MousePosition(50 + 230 * i, 250 + 230 * i, 180, 480) && ClickOperation())
		{
			LookShop = i;
		}
		else if (MousePosition(50 + 230 * i, 250 + 230 * i, 630, 930) && ClickOperation())
		{
			LookShop = i + 4;
		}
	}
	if (ClickOperation() && MousePosition(1000, 1700, 890, 1050))
	{
		if (card[ShopStock[LookShop]].getCost() <= player.getMoney())
		{
			card[ShopStock[LookShop]].setLeave(1);
			player.setMoney(-card[ShopStock[LookShop]].getCost());
			BuyCard++;
		}
	}
}

//宝を売る処理
void ShopSell()
{
	if (MousePosition(1700, 1850, 50, 200) && ClickOperation())
	{
		phase = ChoiceCard;
	}
	for (int i = 0; i < 4; i++)
	{
		if (MouseX >= 50 + 230 * i && MouseX <= 250 + 230 * i)
		{
			if (MouseY >= 180 && MouseY <= 480 && ClickOperation())
			{
				LookSell[0] = i + LookSell[1];
			}
		}
	}

	if (ClickOperation() && MousePosition(1000, 1700, 890, 1050))
	{
		player.setMoney(tresure[HaveTreasure[LookSell[0]]].getPrice());
		HaveTreasure[LookSell[0]] = 100;
		for (int i = 0; i < FoundNum; i++)
		{
			if (HaveTreasure[i + 1] < HaveTreasure[i])
			{
				int Tresures = HaveTreasure[i];
				HaveTreasure[i] = HaveTreasure[i + 1];
				HaveTreasure[i + 1] = Tresures;
				ShopTresureHandle[i] = LoadGraph(PathName[HaveTreasure[i] + CardVariation + 1]);
			}
			if (HaveTreasure[i] == 100)
			{
				ShopTresureHandle[i] = 0;
			}
		}
		FoundNum--;
	}
}