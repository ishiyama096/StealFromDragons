#include "InGame.h"
#include "SpecialEffect.h"

int blackbox = GetRand(10);
int BlackValue;

void Card::setEffect(int drowcard, int damage, int mobility,int sound,int Heal,int leave)
{
	DrawCard = drowcard;
	Damage = damage;
	Mobility = mobility;
	SoundValue = sound;
	LeavesCard = leave;
	Healing = Heal;
}
void Card::setNum(int num)
{
	Number = num;
}
void Card::setCost(int cost) 
{
	Cost = cost;
}
void Card::setLeave(int plus)
{
	LeavesCard += plus;
}
void Card::setRest()
{
	RestCard = 0;
}
int Card::getCost()
{
	return Cost;
}
int Card::getNum()
{
	return Number;
}
void Card::getEffect()
{
	if (Mobility > 0)
	{
		CanMoveNum += Mobility;
	}
	if (Damage > 0)
	{
		player.setAttack(true);
		player.setDamege(Damage);
		if(player.getDamege() >= 10)player.setDamege(-player.getDamege() + 10);
	}
	if (DrawCard > 0)
	{
		DrawNum = DrawCard;
		InHandCard(false);
	}
	if (SoundValue > 0)
	{
		player.setSound(SoundValue);
	}
	if (Healing != 0)
	{
		if (player.getHP() < 8)player.setHP(Healing);
		if (player.getHP() > 8)player.setHP(-player.getHP() + 8);
	}
	switch (Number)
	{
	case 2://ÌŒ@
		RandomTresore(0);
		player.setMoney(1);
		break;
	case 3://‚
		player.setProtect(true);
		break;
	case 6://”²‚¯“¹
		RandomPosition();
		break;
	case 8://Ÿ‚Ìˆêè
		player.setMoney(1);
		break;
	case 10://“¦‚°‚Ìˆêè
		player.setDoT(1);
		player.setCovert(true);
		break;
	case 11://”w…‚Ìw
		player.setProtect(true);
		player.setDoT(3);
		break;
	case 12://¬“×
		blackbox = GetRand(10);
		switch (blackbox)
		{
		case 0:
			player.setHP(-player.getHP() + 8);
			break;
		case 1:
			RandomTresore(1);
			break;
		case 2:
			if (Map[PlayerPiece[1]][PlayerPiece[0]] != 4)
			{
				Map[PlayerPiece[1]][PlayerPiece[0]] = 2;
			}
			break;
		case 3:
			RandomTresore(1);
			BlackValue = GetRand(2)+2;
			player.setHP(-BlackValue);
			break;
		case 4:
			BlackValue = GetRand(4);
			player.setHP(-BlackValue);
			break;
		case 5:
			BlackValue = GetRand(4)+3;
			player.setHP(-BlackValue);
			break;
		case 6:
			RandomPosition();
			break;
		case 7:
			player.setSound(5);
			break;
		case 8:
			BlackValue = GetRand(7) + 1;
			player.setAttack(true);
			player.setDamege(BlackValue);
			break;
		case 9:
			BlackValue = GetRand(9) + 1;
			player.setMoney(BlackValue);
			break;
		case 10:
			BlackValue = GetRand(4) + 1;
			CanMoveNum += BlackValue;
			break;
		}
		break;
	case 14://‹¶ím
		if (Map[PlayerPiece[1]][PlayerPiece[0]] != 4)
		{
			Map[PlayerPiece[1]][PlayerPiece[0]] = 2;
		}
		if (player.getDamege() < 5)
		{
			player.setDamege(6);
		}
		break;
	case 16:
		if (worldLevel == 0)worldLevel = 1;
		for (int i = 0; i < MAPMAXVertical; i++)
		{
			for (int j = 0; j < MAPMAXHorizontal; j++)
			{
				if (Map[i][j] == 3)
				{
					int rand = GetRand(2) + 2;
					if (rand == 4)rand = 5;
					Map[i][j] = rand;
				}
			}
		}
		break;
	}

}
int Card::getLeave()
{
	return LeavesCard;
}
int Card::getRest()
{
	RestCard += 1;
	return LeavesCard - RestCard;
}

//“G—p
void Enemy::setNum(int num)
{
	EnemyNum = num;
}
void Enemy::setEffect(int HP, int damege,bool defeated,int level)
{
	MAXHP = HP;
	EnemyHP = MAXHP;
	EnemyDamage = damege;
	isDefeated = defeated;
	EnemyLevel = level;
}
void Enemy::decreaseHP()
{
	EnemyHP -= player.getDamege();

	if (EnemyHP <= 0)
	{
		isDefeated = true;
	}
}
void Enemy::setHP()
{
	EnemyHP = MAXHP;
}
int Enemy::Damage()
{
	switch (EnemyNum)
	{
	case 4:
		player.setDoT(3);
		EnemyHP += 1;
		break;
	case 5:
		CanMoveNum -= 100;
		break;
	case 6:
		player.setDoT(2);
		break;
	}
	return EnemyDamage;
}
int Enemy::GetHP()
{
	return EnemyHP;
}
void Enemy::EnemyHandleSet(float Rotation,int AnimeIndex,float Size)
{
	EnemyHandle[EnemyNum] = MV1LoadModel(EnemyPath[EnemyNum]);
	MV1SetScale(EnemyHandle[EnemyNum], VGet(0.5f, 0.5f, 0.5f));
	MV1SetRotationXYZ(EnemyHandle[EnemyNum], VGet(0.0f, Rotation * DX_PI_F / 180.0f, 0.0f));
	EnemyAnime = MV1AttachAnim(EnemyHandle[EnemyNum], AnimeIndex, -1, FALSE);
	MV1SetScale(EnemyHandle[EnemyNum], VGet(Size, Size, Size));
}
int Enemy::GetAnimeIndex()
{
	return EnemyAnime;
}

void Enemy::GetEffect()
{
	switch (EnemyNum)
	{
	case 0:
		Score += 1000;
		player.setMoney(1);
		GetCard(3);
		break;
	case 1:
		Score += 3000;
		player.setMoney(5);
		RandomTresore(1);
		break;
	case 2:
		Score += 500;
		player.setMoney(3);
		RandomTresore(0);
		break;
	case 3:
		player.setHP(1);
		Score += 500;
		player.setMoney(1);
		break;
	case 4:
		Score += 10000;
		player.setMoney(30);
		RandomTresore(1);
		break;
	case 5:
		Score += 1000;
		player.setMoney(3);
		CanMoveNum = 0;
		break;
	case 6:
		Score += 3000;
		GetCard(0);
		GetCard(0);
		break;
	case 7:
		Score += 500;
		player.setMoney(3);
		break;
	}
}
int Enemy::GetLevel()
{
	return EnemyLevel;
}

//ƒvƒŒƒCƒ„[
void Player::PlayerSet(int HP, int Damege, int sound, int money, int dot, bool anime1, bool anime2, bool attack, bool move, bool covert, bool protect, bool getTresure,bool battle)
{
	PlayerHP = HP; PlayerDamege = Damege; Sound = sound; Money = money; DoT = dot; isPlayAnime[0] = anime1, isPlayAnime[1] = anime2;
	isAttack = attack; isMove = move; isCovert = covert; isProtect = protect; isGetTresure = getTresure; isBattle = battle;
}

void Player::DoTDamege()
{
	if (DoT > 3)
	{
		PlayerHP -= 2;
		DoT -= 1;
	}
	else if (DoT > 0)
	{
		PlayerHP -= 1;
		DoT -= 1;
	}

}

void Player::BattleDamege()
{
	if (isBattle && !isProtect) PlayerHP -= enemy[RandomEnemy].Damage();
	else if (isBattle && isProtect)isProtect = false;
}