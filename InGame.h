#pragma once
#include "DxLib.h"
#include <string>

#ifndef INGAME_h
#define INGAME_h

extern int HandOfCard[7][2];
extern int PlayerPiece[4];//0：横、1：縦 2:前回の横　3;前回の縦
extern int HaveTreasure[100];
extern int Deck[255];
extern int HandCardHandle[7];
extern int ShopCardHandle[8];

const int MAPMAXHorizontal = 23;//横
const int MAPMAXVertical   = 15;//縦
extern int Map[MAPMAXVertical][MAPMAXHorizontal];//マップ[縦][横]
extern int MapPos[MAPMAXVertical][MAPMAXHorizontal];//マップ[縦][横]


extern bool isStartPhase;
extern bool isFinishFade;
extern bool isDrawMove;
extern bool isDragNow;
extern bool isEnemyAnime;
extern bool isMassEffect;

extern int MoveDirection;
extern int LookCard;
extern int DiceNum;
extern int RandomCard;
extern int RandomEnemy;
extern int CanMoveNum;
extern int MaxSelect;
extern int SelectableNumber;
extern int Score;
extern int DrawNum;
extern int DeckMax;
extern int DeckNow;
extern int EnemyCounter;

enum Phase
{
	InCard,
	ChoiceCard,
	EffectCard,
	ShoppingCard,
	GetTresure,
	Pause,
	Battle
};

const int MapDate[MAPMAXVertical][MAPMAXHorizontal]{
{4, 1, 1, 1, 2, 1, 3, 1, 5, 1, 3, 1, 3, 1, 2, 1, 1, 1, 1, 1, 1, 1, 5},
{1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
{1, 0, 0, 0, 5, 1, 2, 0, 1, 0, 0, 0, 0, 0, 5, 0, 2, 1, 3, 1, 3, 0, 0},
{3, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
{1, 0, 0, 0, 3, 1, 3, 1, 3, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
{1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
{3, 1, 2, 1, 3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 1, 5},
{1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0 ,0 ,1, 0, 0},
{2, 1, 1, 1, 3, 1, 1, 1, 2, 1, 3, 1, 3, 1, 5, 1, 3, 1, 3, 1, 3, 0, 0},
{1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
{3, 0, 0, 0, 0, 0, 0, 0, 3, 1, 3, 0, 2, 1, 1, 1, 1, 1, 3, 0, 0, 0, 0},
{1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
{1, 0, 0, 0, 0, 0, 5, 1, 2, 0, 3, 1, 3, 1, 1, 1, 1, 1, 3, 0, 0, 0, 0},
{1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
{2, 1, 5, 0, 0, 0, 0, 0, 3, 1, 3, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0},
};

const VECTOR PositionDate[48]
{
	VGet(10.0f, 0.0f, 530.0f),
	VGet(1040.0f, 0.0f, 530.0f),
	VGet(2090.0f, 0.0f, 530.0f),
	VGet(2910.0f, 0.0f, 530.0f),
	VGet(4050.0f, 0.0f, 530.0f),
	VGet(5620.0f, 110.0f, 490.0f),
	VGet(7290.0f, 0.0f, 530.0f),
	VGet(7910.0f, 0.0f, 490.0f),

	VGet(1250.0f, 0.0f, -140.0f),
	VGet(1960.0f, 0.0f, -140.0f),
	VGet(7260.0f, 0.0f, -670.0f),
	VGet(7270.0f, 690.0f, -1760.0f),
	VGet(7740.0f, 690.0f, -1380.0f),
	VGet(8180.0f, 690.0f, -1770.0f),

	VGet(-120.0f, 0.0f, -640.0f),

	VGet(1560.0f, 0.0f, -870.0f),
	VGet(2020.0f, 0.0f, -570.0f),
	VGet(2910.0f, 0.0f, -570.0f),

	VGet(-150.0f, 0.0f, -2000.0f),
	VGet(690.0f, 0.0f, -2000.0f),
	VGet(1490.0f, 0.0f, -2000.0f),
	VGet(8370.0f, 690.0f, -2340.0f),
	VGet(8830.0f, 690.0f, -2340.0f),

	VGet(-150.0f, 0.0f, -3050.0f),
	VGet(960.0f, 0.0f, -2960.0f),
	VGet(2910.0f, 430.0f, -2960.0f),
	VGet(4620.0f, 690.0f, -2940.0f),
	VGet(5600.0f, 800.0f, -2950.0f),
	VGet(6700.0f, 690.0f, -2950.0f),
	VGet(7310.0f, 690.0f, -2950.0f),
	VGet(7700.0f, 690.0f, -3220.0f),
	VGet(8110.0f, 690.0f, -2950.0f),

	VGet(-160.0f, 110.0f, -4920.0f),
	VGet(2900.0f, 690.0f, -4710.0f),
	VGet(4030.0f, 690.0f, -4820.0f),
	VGet(5570.0f, 1740.0f, -4550.0f),
	VGet(7120.0f, 1740.0f, -4550.0f),

	VGet(2010.0f, 690.0f, -6050.0f),
	VGet(2910.0f, 690.0f, -6050.0f),
	VGet(4060.0f, 690.0f, -6010.0f),
	VGet(5580.0f, 1740.0f, -5560.0f),
	VGet(7120.0f, 1740.0f, -5530.0f),

	VGet(-180.0f, 0.0f, -6690.0f),
	VGet(960.0f, 0.0f, -6670.0f),
	VGet(2890.0f, 690.0f, -7270.0f),
	VGet(4010.0f, 690.0f, -7270.0f),
	VGet(7140.0f, 1740.0f, -6780.0f),

	VGet(-150.0f, 0.0f, 530.0f),
};

const VECTOR CheckPointDate[23]
{
	VGet(112, 0, -100),
	VGet(-370, 0, -1250),
	VGet(-160, 0, -4150),
	VGet(-160, 140, -4370),
	VGet(-160, 140, -5340),
	VGet(-160, 0, -5590),
	VGet(400, 0, -6880),
	VGet(450, 0, -3150),
	VGet(1860, 430, -2960),
	VGet(1390, 0, -2960),
	VGet(2910, 0, -1400),
	VGet(2910, 430, -2080),
	VGet(2900, 690, -3950),
	VGet(2910, 430, -3560),
	VGet(3750, 430, -2960),
	VGet(4250, 690, -2940),
	VGet(5130, 830, -2940),
	VGet(4950, 690, -2940),
	VGet(6300, 690, -2950),
	VGet(6100, 830, -2950),
	VGet(7700, 1740, -4100),
	VGet(4280, 690, -6010),
	VGet(5130, 1740, -6010),
};

extern Phase phase;
extern Phase phasememory;

extern VECTOR CameraPos;

//===============================================================================

class Player
{
public:
	void PlayerSet(int HP, int Damege, int sound, int money, int dot, bool anime1, bool anime2, bool attack, bool move, bool covert, bool protect, bool getTresure,bool battle);

	//メンバ変数の代入
	void setHP(int hp) { PlayerHP += hp; }
	void setDamege(int Damege) { PlayerDamege += Damege; }
	void setSound(int sound) { Sound += sound; }
	void setMoney(int money) { Money += money; }
	void setDoT(int dot) { DoT += dot; }
	void setAnime1(bool anime1) { isPlayAnime[0] = anime1; }
	void setAnime2(bool anime2) { isPlayAnime[1] = anime2; }
	void setAttack(bool attack) { isAttack = attack; }
	void setMove(bool move) { isMove = move; }
	void setCovert(bool covert) { isCovert = covert; }
	void setProtect(bool protect) { isProtect = protect; }
	void setGetTresure(bool getTresure) { isGetTresure = getTresure; }
	void setBattle(bool battle) { isBattle = battle; }

	//メンバ変数の読み込み
	int getHP() { return PlayerHP; }
	int getDamege() { return PlayerDamege; }
	int getSound() { return Sound; }
	int getMoney() { return Money; }
	int getDoT() { return DoT; }
	bool getAnime1() { return isPlayAnime[0]; }
	bool getAnime2() { return isPlayAnime[1]; }
	bool getAttack() { return isAttack; }
	bool getMove() { return isMove; }
	bool getCovert() { return isCovert; }
	bool getProtect() { return isProtect; }
	bool getGetTresure() { return isGetTresure; }
	bool getBattle() { return isBattle; }

	//メンバ変数を使用した関数
	void DoTDamege();
	void BattleDamege();
private:
	int PlayerHP;
	int PlayerDamege;
	int Sound;
	int Money;
	int DoT;
	bool isPlayAnime[2];
	bool isAttack;
	bool isMove;
	bool isCovert;
	bool isProtect;
	bool isGetTresure;
	bool isBattle;
};

extern Player player;

//===============================================================================

const int CardVariation = 16;
const int BasicCard     = 7;
const int ExpansionCard = 11;

class Card
{
public:
	void setNum(int num);
	void setEffect(int drowcard,int damage,int mobility,int sound,int heal,int leave);
	void setCost(int cost);
	void setLeave(int plus);
	void setRest();
	int  getCost();
	int  getNum();
	int  getLeave();
	int  getRest();
	void getEffect();
private:
	int Number;
	int DrawCard;
	int Damage;
	int Mobility;
	int SoundValue;
	int Cost;
	int LeavesCard;
	int RestCard;
	int Count;
	int Healing;
};

extern Card card[CardVariation];
extern const char* CardExplanation[CardVariation];
//===============================================================================

const int EnemyVariation = 8;

extern int worldLevel;

class Enemy
{
public:
	void setNum(int num);
	void setEffect(int HP,int damege,bool defeated,int level);
	void setHP();
	void decreaseHP();
	void EnemyHandleSet(float Rotation,int AnimeIndex,float Size);
	int GetAnimeIndex();
	int Damage();
	int GetHP();
	int GetLevel();
	void GetEffect();
	int GetMaxHP() { return MAXHP; }
	int GetNum() { return EnemyNum; }
private:
	int EnemyNum;
	int EnemyHP;
	int MAXHP;
	int EnemyDamage;
	bool isDefeated;
	int EnemyAnime;
	int EnemyLevel;
};

extern Enemy enemy[EnemyVariation];

extern const char* EnemyPath[EnemyVariation];

extern int EnemyHandle[EnemyVariation];
//===============================================================================

void InHandCard(bool incard);
void CardChoise();
void StartGame();
void SetCardEffectNumber();
void EffectProcess();
void ScoreSort();
void DragonBreath();
void FadeControl();
void DeckReset();
void setCardCost();
void PositionSetting();
void Variableinitialization();
void setEnemySetting();
void DeleteHandle();
void MovePlayer(int direction, int rotation);
void PauseController();
void BattleSystem();

bool isDragCard();
bool MousePosition(int Xmin, int Xmax, int Ymin, int Ymax);

#endif