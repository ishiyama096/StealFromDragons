#include"MAPEffect.h"

//プレイヤーコマ移動用の関数
void PlayerMovement()
{
	if (!player.getMove())
	{
		switch (MoveDirection)
		{
		case(1):
			if (PlayerPiece[0] < MAPMAXHorizontal - 1)
			{
				if (Map[PlayerPiece[1]][PlayerPiece[0]] != 0 && Map[PlayerPiece[1]][PlayerPiece[0]] != 1)
				{
					PlayerPiece[2] = PlayerPiece[0];
					PlayerPiece[3] = PlayerPiece[1];
				}
				PlayerPiece[0] += 1;
			}
			if (Map[PlayerPiece[1]][PlayerPiece[0]] == 1)
			{
				PlayerPiece[0] += 1;
			}
			if (Map[PlayerPiece[1]][PlayerPiece[0]] == 0)
			{
				PlayerPiece[0] -= 1;
				CanMoveNum += 1;
			}
			break;
		case(2):
			if (PlayerPiece[1] < MAPMAXVertical - 1)
			{
				if (Map[PlayerPiece[1]][PlayerPiece[0]] != 0 && Map[PlayerPiece[1]][PlayerPiece[0]] != 1)
				{
					PlayerPiece[2] = PlayerPiece[0];
					PlayerPiece[3] = PlayerPiece[1];
				}
				PlayerPiece[1] += 1;
			}
			if (Map[PlayerPiece[1]][PlayerPiece[0]] == 1)
			{
				PlayerPiece[1] += 1;
			}
			if (Map[PlayerPiece[1]][PlayerPiece[0]] == 0)
			{
				PlayerPiece[1] -= 1;
				CanMoveNum += 1;
			}
			break;
		case(3):
			if (Map[PlayerPiece[1]][PlayerPiece[0]] == 4)
			{
				PlayerPiece[2] = PlayerPiece[0];
				PlayerPiece[3] = PlayerPiece[1];
				if (!isGameClear)
				{
					for (int i = 0; i < FoundNum; i++)
					{
						TresureScore(i);
					}
				}
				isGameClear = true;
			}
			else if (PlayerPiece[0] > 0)
			{
				if (Map[PlayerPiece[1]][PlayerPiece[0]] != 0 && Map[PlayerPiece[1]][PlayerPiece[0]] != 1)
				{
					PlayerPiece[2] = PlayerPiece[0];
					PlayerPiece[3] = PlayerPiece[1];
				}
				PlayerPiece[0] -= 1;

			}

			if (Map[PlayerPiece[1]][PlayerPiece[0]] == 1)
			{
				PlayerPiece[0] -= 1;
			}
			if (Map[PlayerPiece[1]][PlayerPiece[0]] == 0)
			{
				PlayerPiece[0] += 1;
				CanMoveNum += 1;
			}
			break;
		case(4):
			if (PlayerPiece[1] > 0)
			{
				if (Map[PlayerPiece[1]][PlayerPiece[0]] != 0 && Map[PlayerPiece[1]][PlayerPiece[0]] != 1)
				{
					PlayerPiece[2] = PlayerPiece[0];
					PlayerPiece[3] = PlayerPiece[1];
				}
				PlayerPiece[1] -= 1;
			}
			if (Map[PlayerPiece[1]][PlayerPiece[0]] == 1)
			{
				PlayerPiece[1] -= 1;
			}
			if (Map[PlayerPiece[1]][PlayerPiece[0]] == 0)
			{
				PlayerPiece[1] += 1;
				CanMoveNum += 1;
			}
			break;
		}
		if (Map[PlayerPiece[1]][PlayerPiece[0]] != 0 && Map[PlayerPiece[1]][PlayerPiece[0]] != 1)
		{
			player.setAnime1(true);
			player.setMove(true);
		}
	}

	if (!player.getAnime1() && !player.getBattle())
	{
		MassEffect();
	}
}

void MassEffect()
{
	if (Map[PlayerPiece[1]][PlayerPiece[0]] == 5) 
	{
		RandomTresore(1);
		Map[PlayerPiece[1]][PlayerPiece[0]] = 3;
	}
	if (Map[PlayerPiece[1]][PlayerPiece[0]] == 2 && !player.getBattle() && !isMassEffect)
	{
		CanMoveNum = 0;
		RandomEnemy = GetRand(EnemyVariation - 1);
		while (enemy[RandomEnemy].GetLevel() != worldLevel)
		{
			RandomEnemy = GetRand(EnemyVariation - 1);
		}
		if (enemy[RandomEnemy].GetHP() <= 0) enemy[RandomEnemy].setHP();
		phasememory = phase;
		phase = Battle;
		isMassEffect = true;
	}
	else if (Map[PlayerPiece[1]][PlayerPiece[0]] == 6 && !player.getBattle() && !isMassEffect)
	{
		CanMoveNum = 0;
		RandomEnemy = 4;
		if (enemy[RandomEnemy].GetHP() <= 0) enemy[RandomEnemy].setHP();
		phase = Battle;
		isMassEffect = true;
	}
	else if ((Map[PlayerPiece[1]][PlayerPiece[0]] != 2 && Map[PlayerPiece[1]][PlayerPiece[0]] != 6) && isMassEffect)
	{
		isMassEffect = false;
	}
	else if (Map[PlayerPiece[1]][PlayerPiece[0]] == 2 && player.getCovert())
	{
		Map[PlayerPiece[1]][PlayerPiece[0]] = 3;
	}
}