#pragma once
#include "InGame.h"
#include "Treasure.h"
#include "Shop.h"
enum Direction
{
	right,
	left,
	forward,
	back
};

extern Direction direction;

extern int PlayerHandle[4];
extern int MapHandle[2];
extern int BattleFiledHandle;
extern int HighScoreHandle;
extern int ClickEffectHandle;
extern int IconHandle[25];
extern int Bottomicom[4];
extern int PauseFade[5];
extern int ScoreHandle[3];

extern int AnimeAttachIndex[5];

extern int ClickTimeX, ClickTimeY;

extern bool isClickDraw;
extern int Click;
extern bool isExplanation;
extern bool isTutorial;

extern const char* IconPath[25];

void DrowScreen(Enemy enemy);
void HandCardDraw();
void DrowTresure(int Target);
void DrawMoveArrow();
void DrawShop();
void ClickDraw();
void PlayAnime(int ModelHandle, int AttachIndexNum, int playTimeNum, float oneFrame);
void DebugKey();
void WalkPosSetting();
int isHaveCheckPoint(int x1, int y1, int x2, int y2);
bool isGoalPosition(VECTOR Start, VECTOR Goal);
void DrawIcon();
void DrawTitle();
void DrawHighScore();
void CheckOnePos(int Date);
void CheckTwoPos(int Date1, int Date2);
void PauseScreen();
void EnemyHPDraw(Enemy BattleEnemy);
void DrawBattle(Enemy enemy);
void choiceBattle();
void GameExplanation();
VECTOR PlayerPosition();