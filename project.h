#pragma once
#include "DxLib.h"
#include <string>

#ifndef Project_h
#define Project_h
extern int Handle;
extern int NowGame;
extern int Color;
extern bool BottomDown;
extern bool isStartGame;
extern bool isGameClear;

extern int MouseX;
extern int MouseY;

extern int fontHandle;

enum Screen
{
	Title,
	Ingame,
	HighScore
};

extern Screen screen;


void TitleScreen();
void HighScoreScreen();
void InGameScreen();
bool ClickOperation();

extern const char* PathName[];
extern int HighScoreKeep[3];
#endif