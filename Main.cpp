#include "project.h"
#include "DrawScreen.h"
#include "InGame.h"

//extern宣言した変数の設定
int Handle;
int NowGame = 0;
Screen screen;
int Color = GetColor(0,255,0);

int fontHandle;

bool BottomDown = true;

int HighScoreKeep[3]{27500,7500,0};

const char* PathName[]{
"Material/Title.jpg" ,

"Material/Break.png",
"Material/Mining.png" ,
"Material/Shield.png" ,
"Material/Battle.png" ,
"Material/Run.png" ,
"Material/Way.png",
"Material/Work.png",
"Material/NextOne.png",
"Material/Sword.png",
"Material/CanFastEscape.png",
"Material/CantEscapeWar.png",
"Material/BlackBox.png",
"Material/shout.png",
"Material/Berserker.png",
"Material/HeroSword.png",
"Material/Goesberserk.png",

"Material/TresureJewelry.png",
"Material/TresureKing.png",
"Material/TresureSkull.png",
"Material/TresureBrooch.png"
};


//メイン
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	ChangeWindowMode(TRUE);
    SetGraphMode(1920, 1080,32);
    SetBackgroundColor(0, 250, 250);
	if (DxLib_Init() == -1)		// ＤＸライブラリ初期化処理
	{
		return -1;			// エラーが起きたら直ちに終了
	}
    SetDrawScreen(DX_SCREEN_BACK); //描画先を裏画面に設定

    AddFontResourceExA("Material/craftmincho.otff", FR_PRIVATE, NULL);

    fontHandle = CreateFontToHandle("クラフト明朝", 150, 8, DX_FONTTYPE_ANTIALIASING);

    while (1) {
        if (ProcessMessage() != 0) { // メッセージ処理
            break;//ウィンドウの×ボタンが押されたらループを抜ける
        }
        GetMousePoint(&MouseX, &MouseY);
        switch (screen)
        {
            case Title:
                TitleScreen();
                break;
            case Ingame:
                InGameScreen();
                break;
            case HighScore:
                HighScoreScreen();
                break;
            default:
                break;
        }
    }
    DeleteFontToHandle(fontHandle);

    RemoveFontResourceExA("", FR_PRIVATE, NULL);

    DxLib_End(); // DXライブラリ終了処理
    return 0;
}

//タイトル用の関数
void TitleScreen()
{
    ClearDrawScreen(); // 画面を消す
    DrawTitle();
    if (MouseY >= 570 && MouseY <= 970)
    {
        if (MouseX >= 260 && MouseX <= 960)
        {
            if (ClickOperation())
            {
                screen = HighScore;
            }
            DrawExtendGraph(1000, 600, 1550, 1100, Bottomicom[2], TRUE);
            DrawExtendGraph(300, 550, 950, 1150, Bottomicom[3], TRUE);
            
        }
        else if (MouseX >= 1020 && MouseX <= 1720)
        {
            if (ClickOperation())
            {
                screen = Ingame;
            }
            DrawExtendGraph(950, 550, 1600, 1150, Bottomicom[2], TRUE);
            DrawExtendGraph(350, 600, 900, 1100, Bottomicom[3], TRUE);
        }
        else
        {
            DrawExtendGraph(1000, 600, 1550, 1100, Bottomicom[2], TRUE);
            DrawExtendGraph(350, 600, 900, 1100, Bottomicom[3], TRUE);
        }
    }
    else
    {
        DrawExtendGraph(1000, 600, 1550, 1100, Bottomicom[2], TRUE);
        DrawExtendGraph(350, 600, 900, 1100, Bottomicom[3], TRUE);
    }
    ScreenFlip(); //裏画面を表画面に反映
}

//ハイスコア用の関数
void HighScoreScreen()
{
    isStartGame = true;
    ClearDrawScreen(); // 画面を消す
    //DrawFormatString(90, 80 - 32 * 1, GetColor(255, 255, 255), "%dst  %d", 1, HighScoreKeep[0], GetColor(0, 0, 0));
    //DrawFormatString(90, 80 - 32 * -1, GetColor(255, 255, 255), "%dnd  %d", 2, HighScoreKeep[1], GetColor(0, 0, 0));
    //DrawFormatString(90, 80 - 32 * -3, GetColor(255, 255, 255), "%drd  %d", 3, HighScoreKeep[2], GetColor(0, 0, 0));
    DrawHighScore();
    ScreenFlip(); //裏画面を表画面に反映
    if (ClickOperation())
    {
        screen = Title;
        ScoreHandle[2] = 0;
    }
}

bool ClickOperation()
{
    if ((GetMouseInput() & MOUSE_INPUT_LEFT) == 1 && BottomDown)
    {
        BottomDown = false;
        return true;
    }
    if (CheckHitKeyAll() == 0 && !BottomDown)
    {
        BottomDown = true;
    }
    return false;
}