#include "DrawScreen.h"
#include "project.h"

int FadeIn = 0;
int FadeInClickEffect = 0;
int FadeInTresureEffect = 0;
int PauseFade[5]{ 0,960,540,960,540 };
int TresureMove = 0;
Direction direction = forward;
int PlayerHandle[4];
int AnimeAttachIndex[5];
int TreaureHandle[5];
int HighScoreHandle;
int ShopHandle[3];
int ScoreHandle[3];
int ExplanationHandle[10];
int ExplanationAnime[10];

int MapHandle[2]{ 0,0 };
int ClickEffectHandle = 0;
int ClickTimeX, ClickTimeY = 0;
int Bottomicom[4];
int BattleFiledHandle;
int FadeHandle;
int FlameHandle;
int HPHandle;
int PauseBottomHandle[3];
float PlayTime[6];
int former;
bool isClickDraw;
bool DebugMode = false;
bool farst = true;
bool isCheckPoint[3]{false,false,false};
bool isTresureEffect[2]{ false,false };
bool Filter = false;
bool isExplanation = false;
bool isTutorial = false;
int IconHandle[25];
int FrameHandle;
int TitlePlayerHandle[2];
int Click;
VECTOR Position;
int pos[2];
VECTOR POSITION[3];
int MouseHandle;
int SkyHandle;

const char* IconPath[25]{
	"Material/dragon.png",
	"Material/fire1.png",
	"Material/fire2.png",
	"Material/fire3.png",
	"Material/fire4.png",
	"Material/fire5.png",

	"Material/HP/HP1.png",
	"Material/HP/HP2.png",
	"Material/HP/HP3.png",
	"Material/HP/HP4.png",
	"Material/HP/HP5.png",
	"Material/HP/HP6.png",
	"Material/HP/HP7.png",
	"Material/HP/HP8.png",
	"Material/HP/HP9.png",

	"Material/MoveIcon.png",
	"Material/AttackIcon.png",
	"Material/Hatena.png",
	"Material/coin.png",

	"Material/Not.png",
	"Material/OK.png",

	"Material/MoveDown.png",
	"Material/MoveUp.png",
	"Material/MoveLeft.png",
	"Material/MoveRight.png"
};

const char* TresureName[MAXTRESURE]
{
	"宝石",
	"王冠",
	"水晶の骸",
	"紅石のブローチ"
};

const char* CardName[CardVariation]
{
	"休息",
	"採掘",
	"盾",
	"戦う",
	"走る",
	"抜け道",
	"歩く",
	"次の一手",
	"剣",
	"逃げの一手",
	"背水の陣",
	"混沌を呼ぶ箱",
	"叫ぶ",
	"狂戦士の心得",
	"英傑の剣",
	"狂暴化"
};

const char* EnemyName[EnemyVariation]
{
	"ゴブリン",
	"ゴーレム",
	"ブロッカー",
	"ツボミ",
	"ドラゴン",
	"デスワーム",
	"マジックジャック",
	"フィッシュ"

};

//画面描画関数
void DrowScreen(Enemy enemy)
{
	ClearDrawScreen(); // 画面を消す
	ChangeFontType(DX_FONTTYPE_EDGE);
	static int LightHandle = -1;
	if (LightHandle == -1) {
		LightHandle = CreatePointLightHandle(
			VGet(120.0f, 20000.0f, 600.0f),
			24000.0f,
			0.0f,
			0.0005f,
			0.0f);
	}

	if(MouseHandle == NULL)MouseHandle = LoadGraph("Material/Carsol.png");



	// 通常状態の描画
	if (!player.getBattle() && phase != ShoppingCard)
	{
		//歩きのアニメーションが再生中ならその移動に合わせて位置とカメラを変える
		if (player.getAnime1())
		{
			if (farst)
			{
				Position = PositionDate[MapPos[PlayerPiece[3]][PlayerPiece[2]]];
				farst = false;
			}
			WalkPosSetting();
			MV1SetPosition(PlayerHandle[0], Position);
			SetCameraPositionAndTarget_UpVecY(CameraPos, Position);
			MV1DrawModel(PlayerHandle[0]);
		}

		//アニメーションではないなら固定された位置にコマとカメラをセットする
		else
		{
			MV1SetPosition(PlayerHandle[0], PlayerPosition());
			SetCameraPositionAndTarget_UpVecY(CameraPos, PlayerPosition());
			MV1DrawModel(PlayerHandle[0]);
		}

		//マップの描画
		MV1DrawModel(MapHandle[0]);

		//移動可能な時、画面に移動用のボタンを描画
		if (isDrawMove)
		{
			DrawMoveArrow();
		}

	}
	if (phase == Battle && player.getBattle())
	{
		DrawBattle(enemy);
	}

	SetUseZBufferFlag(false);
	DrawIcon();




	switch (phase)
	{
	case InCard:
		break;
	case ChoiceCard:
		TreaureHandle[3] = 0;
		HandCardDraw();
		if (isExplanation)
		{
			GameExplanation();
		}
		break;
	case EffectCard:
		break;
	case ShoppingCard:
		DrawShop();
		break;
	case GetTresure:
		DrowTresure(HaveTreasure[FoundNum - 1]);
		break;
	case Pause:
		PauseScreen();
		break;
	case Battle:
		if (!player.getBattle())
		{
			choiceBattle();
		}
		break;
	}
	if ((isStartPhase || (!isStartPhase && !isFinishFade)) && !isTutorial)FadeControl();
	ClickDraw();

	////デバッグ用　3D空間上の位置
//DrawFormatString(1000, 200, GetColor(255, 255, 255), "x1:%f", Position.x, GetColor(0, 0, 0));
//DrawFormatString(1000, 300, GetColor(255, 255, 255), "y1:%f", Position.y, GetColor(0, 0, 0));
//DrawFormatString(1000, 400, GetColor(255, 255, 255), "z1:%f", Position.z, GetColor(0, 0, 0));

//デバッグ用　数値上の位置
//DrawFormatString(0, 200, GetColor(255, 255, 255), "x1:%d", PlayerPiece[0], GetColor(0, 0, 0));
//DrawFormatString(0, 300, GetColor(255, 255, 255), "y1:%d", PlayerPiece[1], GetColor(0, 0, 0));
//DrawFormatString(0, 400, GetColor(255, 255, 255), "x2:%d", PlayerPiece[2], GetColor(0, 0, 0));
//DrawFormatString(0, 500, GetColor(255, 255, 255), "y2:%d", PlayerPiece[3], GetColor(0, 0, 0));

//////デバッグ用　フラグの確認
	//DrawFormatString(500, 300, GetColor(255, 255, 255), "flag1:%d", player.getAttack(), GetColor(0, 0, 0));
	//DrawFormatString(500, 400, GetColor(255, 255, 255), "flag2:%d", player.getAnime2(), GetColor(0, 0, 0));
	//DrawFormatString(500, 500, GetColor(255, 255, 255), "flag3:%d", Exp, GetColor(0, 0, 0));
	DrawExtendGraph(MouseX - 10, MouseY - 10, MouseX + 10, MouseY + 10, MouseHandle, TRUE);
	ScreenFlip(); //裏画面を表画面に反映
}

//手札の描画関数
void HandCardDraw()
{
	if (FlameHandle == NULL)
	{
		FlameHandle = LoadGraph("Material/window.png");
	}
	//手札の表示。選択されている手札は上に表示され、ドラッグとともに移動する。使い終わったカードは灰色になる
	for (int i = 0; i < 6; i++)
	{
		if (HandOfCard[i][0] != 0)
		{
			if (HandCardHandle[i] == 0)
			{
				HandCardHandle[i] = LoadGraph(PathName[HandOfCard[i][0]]);
			}
			if (HandOfCard[i][1] == 2)
			{
				GraphFilter(HandCardHandle[i], DX_GRAPH_FILTER_MONO, 0, 7);
			}
			if (LookCard == i && isDragNow)
			{
				DrawExtendGraph(MouseX - 90, MouseY - 150,MouseX + 90, MouseY + 150, HandCardHandle[i], TRUE);
				DrawExtendGraph(1250, 220, 1900, 1040, FlameHandle, TRUE);
				DrawExtendGraph(1450, 300, 1700, 680, HandCardHandle[i], TRUE);

				SetFontSize(30);
				DrawFormatString(1450, 700, GetColor(255, 255, 255), CardName[HandOfCard[i][0] - 1], GetColor(0, 0, 0));
				DrawFormatString(1350, 740, GetColor(255, 255, 255), CardExplanation[HandOfCard[i][0] - 1], GetColor(0, 0, 0));
				SetFontSize(38);
			}
			else if (LookCard == i)
			{
				DrawExtendGraph(20 + 200 * i, 580, 200 + 200 * i, 880, HandCardHandle[i], TRUE);
				DrawExtendGraph(1250, 220, 1900, 1040, FlameHandle, TRUE);
				DrawExtendGraph(1450, 300, 1700, 680, HandCardHandle[i], TRUE);
				
				SetFontSize(30);
				DrawFormatString(1450, 700, GetColor(255, 255, 255), CardName[HandOfCard[i][0] - 1], GetColor(0, 0, 0));
				DrawFormatString(1350, 740, GetColor(255, 255, 255), CardExplanation[HandOfCard[i][0] - 1], GetColor(0, 0, 0));
				SetFontSize(38);
			}
			else
			{
				DrawExtendGraph(20 + 200 * i, 780, 200 + 200 * i, 1080, HandCardHandle[i], TRUE);
			}
		}
	}
}

//クリックエフェクトを表示する関数
void ClickDraw()
{
	if (isClickDraw)
	{
		FadeInClickEffect += 15;
		if (FadeInClickEffect > 220)
		{
			FadeInClickEffect = 220;
			isClickDraw = false;
		}
	}
	else if(!isClickDraw && FadeInClickEffect > 0)
	{
		FadeInClickEffect -= 15;
		if (FadeInClickEffect < 0)
		{
			FadeInClickEffect = 0;
		}
	}
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, FadeInClickEffect);

	DrawExtendGraph(ClickTimeX - 20, ClickTimeY - 20, ClickTimeX + 20,ClickTimeY + 20, ClickEffectHandle, TRUE);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

//ターンごとのフェードインを判定する関数
void FadeControl()
{
	if (isStartPhase)
	{
		isFinishFade = false;
		FadeIn += 5;
		if (FadeIn > 300)
		{
			FadeIn = 300;
			isStartPhase = false;
		}
	}
	else
	{
		FadeIn -= 5;
		if (FadeIn < 0)
		{
			FadeIn = 0;
			isFinishFade = true;
		}
	}
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, FadeIn);
	if (FadeHandle == NULL)
	{
		FadeHandle = LoadGraph("Material/caption.png");
	}
	DrawExtendGraph(0 , 0, 1920, 1080, FadeHandle, TRUE);
	DrawExtendGraph(0, 0, 1920, 1080, FadeHandle, TRUE);
	DrawExtendGraph(0, 0, 1920, 1080, FadeHandle, TRUE);
	SetFontSize(256);
	switch (phase)
	{
	case InCard:
		DrawFormatStringToHandle(450, 450, GetColor(255, 255, 255),fontHandle, "ドローフェーズ", GetColor(0, 0, 0));
		break;
	case ChoiceCard:
		DrawFormatStringToHandle(450, 450, GetColor(255, 255, 255),fontHandle, "チョイスフェーズ", GetColor(0, 0, 0));
		break;
	case EffectCard:
		DrawFormatStringToHandle(450, 450, GetColor(255, 255, 255),fontHandle, "ムーブフェーズ", GetColor(0, 0, 0));
		break;
	case ShoppingCard:
		DrawFormatString(40, 80, GetColor(255, 255, 255), "好きなカードを買うといい", GetColor(0, 0, 0));
		break;
	}
	SetFontSize(48);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

//宝を入手した時にそれを映す関数
void DrowTresure(int Target)
{
	ClearDrawScreen(); // 画面を消す
	SetCameraPositionAndTarget_UpVecY(VGet(-40.0f, 150.0f, -1080.0f), VGet(-40.0f, 140.0f, 0.0f));
	static int LightHandle = -1;
	if (LightHandle == -1) {
		LightHandle = CreatePointLightHandle(
			VGet(120.0f, 20000.0f, 600.0f),
			24000.0f,
			0.0f,
			0.0005f,
			0.0f);
	}

	if (TreaureHandle[0] == NULL)
	{
		TreaureHandle[0] = MV1LoadModel("Material/HighScoreScene.mv1");
		TreaureHandle[1] = MV1LoadModel("Material/chest_close.mv1");
		TreaureHandle[2] = MV1LoadModel("Material/chest_open.mv1");
		MV1SetRotationXYZ(TreaureHandle[0], VGet(0.0f, 180.0f * DX_PI_F / 180.0f, 0.0f));
		MV1SetRotationXYZ(TreaureHandle[1], VGet(0.0f, 90.0f * DX_PI_F / 180.0f, 0.0f));
		MV1SetRotationXYZ(TreaureHandle[2], VGet(0.0f, 90.0f * DX_PI_F / 180.0f, 0.0f));
		MV1SetPosition(TreaureHandle[1], VGet(-40, 47, -770));
		MV1SetPosition(TreaureHandle[2], VGet(-40, 47, -770));
		MV1SetScale(TreaureHandle[1], VGet(2, 2, 2));
		MV1SetScale(TreaureHandle[2], VGet(2, 2, 2));
		TreaureHandle[4] = LoadGraph("Material/message.png");
	}
	
	MV1DrawModel(TreaureHandle[0]);
	if (Click == 0)
	{
		MV1DrawModel(TreaureHandle[1]);
		if (TreaureHandle[3] == 0)
		{
			TreaureHandle[3] = LoadGraph(PathName[CardVariation + Target + 1]);
		}
		
		isTresureEffect[0] = true;
	}
	else if (Click == 1)
	{
		if (isTresureEffect[0])
		{
			FadeInTresureEffect += 5;
			if (FadeInTresureEffect > 220)
			{
				FadeInTresureEffect = 220;
				isTresureEffect[0] = false;
			}
			MV1DrawModel(TreaureHandle[1]);
		}
		else if (!isTresureEffect[0] && FadeInTresureEffect > 0)
		{
			FadeInTresureEffect -= 5;
			if (FadeInTresureEffect < 0)
			{
				FadeInTresureEffect = 0;
			}
			MV1DrawModel(TreaureHandle[2]);
			DrawExtendGraph(865, 380 + TresureMove, 1065, 680 + TresureMove, TreaureHandle[3], TRUE);
			DrawExtendGraph(350, 880, 1550, 1080, TreaureHandle[4], TRUE);
			DrawFormatString(500, 980, GetColor(255, 255, 255), "財宝　『%s』 を手に入れた", TresureName[Target], GetColor(0, 0, 0));
		}
		else
		{
			MV1DrawModel(TreaureHandle[2]);
			DrawExtendGraph(865, 380 + TresureMove, 1065, 680 + TresureMove, TreaureHandle[3], TRUE);
			DrawExtendGraph(350, 880, 1550, 1080, TreaureHandle[4], TRUE);
			DrawFormatString(500, 980, GetColor(255, 255, 255), "財宝　『%s』 を手に入れた", TresureName[Target], GetColor(0, 0, 0));
			if (!isTresureEffect[1])
			{
				TresureMove += 1;
				if (TresureMove > 40)
				{
					TresureMove = 40;
					isTresureEffect[1] = true;
				}
			}
			else
			{
				TresureMove -= 1;
				if (TresureMove < 0)
				{
					TresureMove = 0;
					isTresureEffect[1] = false;
				}
			}
		}
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, FadeInTresureEffect);
		DrawBox(0, 0, 1920, 1080, GetColor(255, 255, 255), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
	else if (Click >= 2)
	{
		Click = 0;
		isTresureEffect[0] = false;
		TresureMove = 0;
	}
}

//動く方向を示す矢印を表示する関数
void DrawMoveArrow()
{
	DrawExtendGraph(1680, 820, 1780, 920, IconHandle[24], TRUE);

	DrawExtendGraph(1580, 920, 1680, 1020, IconHandle[21], TRUE);

	DrawExtendGraph(1580, 720, 1680, 820, IconHandle[22], TRUE);

	DrawExtendGraph(1480, 820, 1580, 920, IconHandle[23], TRUE);
}

//ショップを映す関数
void DrawShop()
{
	ClearDrawScreen();
	SetCameraPositionAndTarget_UpVecY(VGet(100.0f, 190.0f, -400.0f), VGet(100.0f, 190.0f, 0.0f));
	if (ShopHandle[0] == NULL)
	{
		ShopHandle[0] = LoadGraph("Material/ShopBackGround.png");
		ShopHandle[1] = LoadGraph("Material/ShopBuy.png");
		ShopHandle[2] = LoadGraph("Material/ShopSell.png");
	}
	DrawExtendGraph(0, 0,1920, 1080, ShopHandle[0], TRUE);
	DrawExtendGraph(1700, 50, 1850, 200, Bottomicom[0], TRUE);
	switch (shopState)
	{
	case Standby:
		SetFontSize(108);
		if (Filter)
		{
			ShopHandle[1] = LoadGraph("Material/ShopBuy.png"); Filter = false;
		}
		DrawExtendGraph(1000, 340, 1650, 550, ShopHandle[1], TRUE);
		DrawFormatString(1200, 390, GetColor(255, 255, 255), "買う", GetColor(0, 0, 0));
		DrawExtendGraph(1000, 640, 1650, 850, ShopHandle[2], TRUE);
		DrawFormatString(1200, 690, GetColor(255, 255, 255), "売る", GetColor(0, 0, 0));
		SetFontSize(48);
		MV1SetPosition(PlayerHandle[3], VGet(0, 0, -200));
		MV1SetRotationXYZ(PlayerHandle[3], VGet(0.0f,0.0f, 0.0f));
		MV1DrawModel(PlayerHandle[3]);
		PlayAnime(PlayerHandle[3], 4, 4, 0.5f);
		break;
	case Buy:
		for (int i = 0; i < 4; i++)
		{
			DrawExtendGraph(50 + 230 * i, 180, 250 + 230 * i, 480, ShopCardHandle[i], TRUE);
		}
		for (int i = 0; i < 4; i++)
		{
			DrawExtendGraph(50 + 230 * i, 630, 250 + 230 * i, 930, ShopCardHandle[i + 4], TRUE);
		}
		DrawExtendGraph(1000, 890, 1700, 1050, ShopHandle[1], TRUE);
		if (card[ShopStock[LookShop]].getCost() > player.getMoney())
		{
			GraphFilter(ShopHandle[1], DX_GRAPH_FILTER_MONO, 0, 7);
			Filter = true;
		}
		else if(Filter)
		{
			ShopHandle[1] = LoadGraph("Material/ShopBuy.png"); Filter = false;
		}
		DrawFormatString(1200, 940, GetColor(255, 255, 255), "%d / %d Money", card[ShopStock[LookShop]].getCost(), player.getMoney(), GetColor(0, 0, 0));
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 100);
		DrawBox(1000, 50, 1700, 870, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		DrawExtendGraph(1175, 80, 1475, 530, ShopCardHandle[LookShop], TRUE);
		SetFontSize(35);
		DrawFormatString(1200, 600, GetColor(255, 255, 255), CardName[card[ShopStock[LookShop]].getNum() - 1], GetColor(0, 0, 0));
		SetFontSize(30);
		DrawFormatString(1120, 650, GetColor(255, 255, 255), CardExplanation[card[ShopStock[LookShop]].getNum()-1], GetColor(0, 0, 0));

		DrawFormatString(1120, 800, GetColor(255, 255, 255),"%d枚所持", card[ShopStock[LookShop]].getLeave(), GetColor(0, 0, 0));
		SetFontSize(48);
		break;
	case Sell:
		for (int i = 0; i < 4; i++)
		{
			if (ShopTresureHandle[i + LookSell[1]] != 0)
			{
				DrawExtendGraph(50 + 230 * i, 180, 250 + 230 * i, 480, ShopTresureHandle[i + LookSell[1]], TRUE);
			}
		}
		DrawExtendGraph(1000, 890, 1700, 1050, ShopHandle[1], TRUE);

		DrawFormatString(1200, 940, GetColor(255, 255, 255), "Get %d Money", tresure[HaveTreasure[LookSell[0]]].getPrice(), GetColor(0, 0, 0));
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 100);
		DrawBox(1000, 50, 1700, 870, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		DrawExtendGraph(1175, 80, 1475, 530, ShopTresureHandle[LookSell[0]], TRUE);
		DrawTriangle(950, 210, 1000, 460, 950, 710, GetColor(255, 255, 255), TRUE);
		break;
	}

}

//プレイヤーの位置をマップ配列の現在地から呼び出して代入する関数
VECTOR PlayerPosition()
{
	int pos = MapPos[PlayerPiece[1]][PlayerPiece[0]];
	if(!DebugMode)Position = PositionDate[pos];

	switch (direction)
	{
	case right:
		CameraPos = VGet(-1500.0f + Position.x, 1200.0f + Position.y, 0.0f + Position.z);
		break;
	case left:
		CameraPos = VGet(1500.0f + Position.x, 1200.0f + Position.y, 0.0f + Position.z);
		break;
	case forward:
		CameraPos = VGet(0.0f + Position.x, 1200.0f + Position.y, 1500.0f + Position.z);
		break;
	case back:
		CameraPos = VGet(0.0f + Position.x, 1200.0f + Position.y, -1500.0f + Position.z);
		break;
	}
	return Position;
}

//アニメーション再生用の関数
void PlayAnime(int ModelHandle,int AttachIndexNum ,int playTimeNum,float oneFrame)
{
	float playTime = PlayTime[playTimeNum];
	PlayTime[playTimeNum] += oneFrame;
	float AnimeTotalTime = MV1GetAttachAnimTotalTime(ModelHandle, AnimeAttachIndex[AttachIndexNum]);
	if (isEnemyAnime)
	{
		AnimeTotalTime = MV1GetAttachAnimTotalTime(ModelHandle, AttachIndexNum);
		MV1SetAttachAnimTime(ModelHandle, AttachIndexNum, playTime);
	}
	else
	{
		MV1SetAttachAnimTime(ModelHandle, AnimeAttachIndex[AttachIndexNum], playTime);
	}
	
	if (PlayTime[playTimeNum] >= AnimeTotalTime)
	{
		PlayTime[playTimeNum] = 0;
		if (player.getAnime2())
		{
			player.setAnime2(false);
		}
		if (isEnemyAnime)
		{
			isEnemyAnime = false;
		}
	}
}

//プレイヤーが道を歩く移動をするための関数
void WalkPosSetting()
{
	pos[0] = MapPos[PlayerPiece[1]][PlayerPiece[0]];
	pos[1] =MapPos[PlayerPiece[3]][PlayerPiece[2]];//0:移動後の位置　1:移動前の位置
	if (isHaveCheckPoint(0, 0, 0, 0) != 0)
	{
		POSITION[0] = PositionDate[47];  POSITION[1] = PositionDate[0];
	}
	if (isHaveCheckPoint(0, 0, 0, 3) != 0)CheckOnePos(0);

	else if (isHaveCheckPoint(0, 3, 0, 6) != 0)CheckOnePos(1);

	else if (isHaveCheckPoint(0, 8, 0, 10) == 2)CheckTwoPos(2, 3);

	else if (isHaveCheckPoint(0, 8, 0, 10) == 1)CheckTwoPos(3, 2);

	else if (isHaveCheckPoint(0, 10, 0, 14) == 2)CheckTwoPos(4, 5);

	else if (isHaveCheckPoint(0, 10, 0, 14) == 1)CheckTwoPos(5, 4);

	else if (isHaveCheckPoint(2, 14, 0, 14) != 0)CheckOnePos(6);

	else if (isHaveCheckPoint(4, 8, 0, 8) != 0)CheckOnePos(7);

	else if (isHaveCheckPoint(8, 8, 4, 8) == 1)CheckTwoPos(9, 8);

	else if (isHaveCheckPoint(8, 8, 4, 8) == 2)CheckTwoPos(8, 9);

	else if (isHaveCheckPoint(8, 4, 8, 8) == 1)CheckTwoPos(11, 10);

	else if (isHaveCheckPoint(8, 4, 8, 8) == 2)CheckTwoPos(10, 11);

	else if (isHaveCheckPoint(8, 8, 8, 10) == 1)CheckTwoPos(12, 13);

	else if (isHaveCheckPoint(8, 8, 8, 10) == 2)CheckTwoPos(13, 12);

	else if (isHaveCheckPoint(10, 8, 8, 8) == 1)CheckTwoPos(14, 15);

	else if (isHaveCheckPoint(10, 8, 8, 8) == 2)CheckTwoPos(15, 14);

	else if (isHaveCheckPoint(12, 8, 10, 8) == 1)CheckTwoPos(17, 16);

	else if (isHaveCheckPoint(12, 8, 10, 8) == 2)CheckTwoPos(16, 17);

	else if (isHaveCheckPoint(14, 8, 12, 8) == 1)CheckTwoPos(19, 18);

	else if (isHaveCheckPoint(14, 8, 12, 8) == 2)CheckTwoPos(18, 19);

	else if (isHaveCheckPoint(18, 10, 18, 8) != 0)CheckOnePos(20);

	else if (isHaveCheckPoint(10, 12, 12, 12) == 1)CheckTwoPos(22, 21);

	else if (isHaveCheckPoint(10, 12, 12, 12) == 2)CheckTwoPos(21, 22);

	else
	{
		POSITION[0] = PositionDate[pos[0]];  POSITION[1] = PositionDate[pos[1]];
	}
	POSITION[2] = VSub(POSITION[0], POSITION[1]);
	POSITION[2] = VGet(POSITION[2].x / 100, POSITION[2].y / 100, POSITION[2].z / 100);
	Position.x += POSITION[2].x;
	Position.y += POSITION[2].y;
	Position.z += POSITION[2].z;
	CameraPos = VGet(0.0f + Position.x, 1200.0f + Position.y, 1500.0f + Position.z);
	PlayAnime(PlayerHandle[0], 0, 0, 1);
	if (isGoalPosition(Position,PositionDate[pos[0]]))
	{
		player.setAnime1(false);
		farst = true;
		for (int i = 0; i < 3; i++)
		{
			isCheckPoint[i] = false;
		}
	}

}

//WalkPosSettingにて、曲道が1つある時の動き
void CheckOnePos(int Date)
{
	if (!isCheckPoint[0])
	{
		POSITION[0] = CheckPointDate[Date];  POSITION[1] = PositionDate[pos[1]];
		if (isGoalPosition(Position, CheckPointDate[Date]))isCheckPoint[0] = true;
	}
	else
	{
		POSITION[0] = PositionDate[pos[0]];  POSITION[1] = CheckPointDate[Date];
	}
}

//WalkPosSettingにて、曲道が2つある時の動き
void CheckTwoPos(int Date1,int Date2)
{
	if (!isCheckPoint[0])
	{
		POSITION[0] = CheckPointDate[Date1];  POSITION[1] = PositionDate[pos[1]];
		if (isGoalPosition(Position, CheckPointDate[Date1]))isCheckPoint[0] = true;
	}
	else if (!isCheckPoint[1])
	{
		POSITION[0] = CheckPointDate[Date2];  POSITION[1] = CheckPointDate[Date1];
		if (isGoalPosition(Position, CheckPointDate[Date2]))isCheckPoint[1] = true;
	}
	else
	{
		POSITION[0] = PositionDate[pos[0]];  POSITION[1] = CheckPointDate[Date2];
	}
}

//座標位置を確認するためのデバッグコマンド
void DebugKey()
{
	if (CheckHitKey(KEY_INPUT_A) == 1)
	{
		Position.x -= 1;
	}
	if (CheckHitKey(KEY_INPUT_S) == 1)
	{
		Position.z -= 1;
	}
	if (CheckHitKey(KEY_INPUT_D) == 1)
	{
		Position.x += 1;
	}
	if (CheckHitKey(KEY_INPUT_W) == 1)
	{
		Position.z += 1;
	}
	if (CheckHitKey(KEY_INPUT_Q) == 1)
	{
		Position.y += 1;
	}
	if (CheckHitKey(KEY_INPUT_E) == 1)
	{
		Position.y -= 1;
	}
	if (CheckHitKey(KEY_INPUT_SPACE) == 1 && !DebugMode)
	{
		DebugMode = !DebugMode;
	}
}

//移動時の動きが変わるところの確認
int isHaveCheckPoint(int x1, int y1, int x2, int y2)
{
	if((PlayerPiece[0] == x1 && PlayerPiece[1] == y1 && PlayerPiece[2] == x2 && PlayerPiece[3] == y2))
	{
		return 1;
	}
	else if ((PlayerPiece[0] == x2 && PlayerPiece[1] == y2 && PlayerPiece[2] == x1 && PlayerPiece[3] == y1))
	{
		return 2;
	}
	else
	{
		return 0;
	}
}

//WalkPosSettingにて、目的地に着いたかどうかの判定
bool isGoalPosition(VECTOR Start, VECTOR Goal)
{
	float distance[3];
	distance[0] = Start.x - Goal.x;
	distance[1] = Start.y - Goal.y;
	distance[2] = Start.z - Goal.z;
	if (distance[0] < 10.51 && distance[0] > -10.51)
	{
		if (distance[1] < 10.51 && distance[1] > -10.51)
		{
			if (distance[2] < 10.51 && distance[2] > -10.51)
			{
				return true;
			}
		}
	}
	return false;
}

//音、HPの描画
void DrawIcon()
{
	DrawExtendGraph(1100, 10, 1300, 210, IconHandle[0], TRUE);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 220);
	DrawRoundRect(-200, 0, 700, 200, 100, 100, GetColor(0, 0, 0), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	for (int i = 1; i < 6; i++)
	{
		if (player.getSound() >= i)
		{
			DrawRotaGraph(1330 + 65 * (i-1), 100, 0.8f, 3.14f * 1.5f, IconHandle[i], TRUE);
		}
	}
	for (int i = 0; i < 9; i++)
	{
		if (player.getHP() == i)
		{
			DrawExtendGraph(0, -50, 500, 150, IconHandle[15 - (i+1)], TRUE);
		}
	}
	DrawExtendGraph(1700, 50, 1850, 200, Bottomicom[0], TRUE);
	DrawExtendGraph(500, 30, 550, 80, IconHandle[18], TRUE);
	SetFontSize(38);
	DrawFormatString(550, 30, GetColor(255, 255, 255), "x%d", player.getMoney(), GetColor(0, 0, 0));
	switch (phase)
	{
	case InCard:
		DrawFormatString(100, 100, GetColor(255, 255, 255), "画面をクリック", GetColor(0, 0, 0));
		break;
	case ChoiceCard:
		for (int i = 0; i < MaxSelect - SelectableNumber; i++)
		{
			DrawExtendGraph(50 + 80 * i, 75, 125 + 80 * i, 150, IconHandle[17], TRUE);
		}
		DrawFormatString(0, 150, GetColor(255, 255, 255), "ここをクリックでヒント", GetColor(0, 0, 0));
		SetFontSize(38);
		break;
	case EffectCard:
		if (player.getBattle() && player.getAttack())
		{
			if (player.getDamege() >= 4)
			{
				DrawExtendGraph(0, 200, 200, 400, IconHandle[16], TRUE);
				SetFontSize(68);
				DrawFormatString(190, 300, GetColor(255, 255, 255), "x%d", player.getDamege(), GetColor(0, 0, 0));
				SetFontSize(48);
			}
			else
			{
				for (int i = 0; i < player.getDamege(); i++)
				{
					DrawExtendGraph(0 + 210 * i, 200, 200 + 210 * i, 400, IconHandle[16], TRUE);
				}
			}
			
		}
		for (int i = 0; i < CanMoveNum; i++)
		{
			DrawExtendGraph(50 + 80 * i, 75, 125 + 80 * i, 150, IconHandle[15], TRUE);
		}
		/*DrawFormatString(0, 150, GetColor(255, 255, 255), "ここをクリックでヒント", GetColor(0, 0, 0));*/
		break;
	}
}

//タイトルの描画
void DrawTitle()
{
	if (TitlePlayerHandle[0] == NULL)
	{
		TitlePlayerHandle[0] = MV1LoadModel("Material/Running.mv1");
		MV1SetShapeRate(TitlePlayerHandle[0], 4, 1);
		MV1SetScale(TitlePlayerHandle[0], VGet(3.5f, 3.5f, 3.5f));

		AnimeAttachIndex[2] = MV1AttachAnim(TitlePlayerHandle[0], 1, -1, FALSE);
	}
	if (TitlePlayerHandle[1] == NULL)
	{
		TitlePlayerHandle[1] = MV1LoadModel("Material/Title.mv1"); // 画像のロード
		SkyHandle = LoadGraph("Material/sky.jpg");
	}
	if (Bottomicom[2] == NULL)
	{
		Bottomicom[2] = LoadGraph("Material/StartBottom.png");
		Bottomicom[3] = LoadGraph("Material/HighScore.png");
	}
	static int LightHandle = -1;
	if (LightHandle == -1) {
		LightHandle = CreatePointLightHandle(
			VGet(120.0f, 20000.0f, 600.0f),
			24000.0f,
			0.0f,
			0.0005f,
			0.0f);
	}

	DrawExtendGraph(0, 0, 2000, 1600, SkyHandle, TRUE);
	MV1SetPosition(TitlePlayerHandle[0], VGet(0, 0, -200));
	MV1DrawModel(TitlePlayerHandle[1]);
	MV1DrawModel(TitlePlayerHandle[0]);
	PlayAnime(TitlePlayerHandle[0], 2, 2, 0.5f);
	SetCameraPositionAndTarget_UpVecY(VGet(0.0f, 50.0f, -1080.0f), VGet(0.0f, 340.0f,0));
	SetFontSize(128);
	ChangeFontType(DX_FONTTYPE_EDGE);
	DrawStringToHandle(400, 80,"Steal Form Dragon", GetColor(0, 0, 0),fontHandle, GetColor(255, 255, 255));
	SetFontSize(48);
}

//ハイスコア画面の描画
void DrawHighScore()
{
	if (ScoreHandle[0] == NULL)
	{
		ScoreHandle[0] = LoadGraph("Material/scroll.png");
		ScoreHandle[1] = LoadGraph("Material/result.png");
	}
	DrawExtendGraph(-150, -300, 2070, 1200, ScoreHandle[0], TRUE);
	DrawExtendGraph(500, 50, 1420, 200, ScoreHandle[1], TRUE);
	SetFontSize(78);
	DrawFormatString(900, 450, GetColor(255, 255, 255), "見つけた財宝：%d 個", FoundNum, GetColor(0, 0, 0));
	DrawFormatString(900, 650, GetColor(255, 255, 255), "倒してきた敵：%d 体", EnemyCounter, GetColor(0, 0, 0));
	DrawFormatString(900, 850, GetColor(255, 255, 255), "総合スコア：%d", Score, GetColor(0, 0, 0));
	SetFontSize(48);
	if (ScoreHandle[2] == NULL)
	{
		if (Score < 5000)ScoreHandle[2] = LoadGraph("Material/ScoreIcon/ScoreC.png");
		if(Score >= 5000 && Score < 25000)ScoreHandle[2] = LoadGraph("Material/ScoreIcon/ScoreB.png");
		if (Score >= 25000 && Score < 50000)ScoreHandle[2] = LoadGraph("Material/ScoreIcon/ScoreA.png");
		if (Score >= 50000)ScoreHandle[2] = LoadGraph("Material/ScoreIcon/ScoreS.png");
	}
	DrawExtendGraph(200, 200, 900, 900, ScoreHandle[2], TRUE);
}

//ポーズ画面の描画
void PauseScreen()
{
	if (PauseBottomHandle[0] == NULL)
	{
		PauseBottomHandle[0] = LoadGraph("Material/PauseBottom1.png");
		PauseBottomHandle[1] = LoadGraph("Material/PauseBottom2.png");
		PauseBottomHandle[2] = LoadGraph("Material/PauseBottom3.png");
	}
	if (PauseFade[0] == 0)
	{
		PauseFade[1] -= 18;
		PauseFade[2] -= 10;
		PauseFade[3] += 18;
		PauseFade[4] += 10;
		if (PauseFade[1] < 0)
		{
			PauseFade[1] = 0;
		}
		if (PauseFade[2] < 0)
		{
			PauseFade[2] = 0;
		}
		if (PauseFade[3] > 1920)
		{
			PauseFade[3] = 1920;
		}
		if (PauseFade[4] > 1080)
		{
			PauseFade[4] = 1080;
		}
		if (PauseFade[1] < 1 && PauseFade[4] >1079)
		{
			PauseFade[0] = 1;
		}
	}
	if (PauseFade[0] == 2)
	{
		PauseFade[1] += 18;
		PauseFade[2] += 10;
		PauseFade[3] -= 18;
		PauseFade[4] -= 10;
		if (PauseFade[1] > 960)
		{
			PauseFade[1] = 960;
		}
		if (PauseFade[2] > 540)
		{
			PauseFade[2] = 540;
		}
		if (PauseFade[3] < 960)
		{
			PauseFade[3] = 960;
		}
		if (PauseFade[4] < 540)
		{
			PauseFade[4] = 540;
		}
		if (PauseFade[1] > 950 && PauseFade[4] < 550)
		{
			phase = phasememory;
			PauseFade[0] = 0;
		}
	}
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 220);
	DrawBox(PauseFade[1], PauseFade[2], PauseFade[3], PauseFade[4], GetColor(0, 0, 0), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	switch (PauseFade[0])
	{
	case 1:
		//DrawExtendGraph(100, 150, 700, 350, PauseBottomHandle[0], TRUE);
		//DrawString(300, 225, "操作説明", GetColor(255, 255, 255));
		DrawExtendGraph(100, 450, 700, 650, PauseBottomHandle[1], TRUE);
		DrawString(250, 525, "ゲームへ戻る", GetColor(255, 255, 255));
		DrawExtendGraph(100, 750, 700, 950, PauseBottomHandle[2], TRUE);
		DrawString(250, 825, "リタイアする", GetColor(255, 255, 255));
		MV1SetPosition(PlayerHandle[3], VGet(PlayerPosition().x - 50, PlayerPosition().y + 920, PlayerPosition().z + 1400));
		MV1SetRotationXYZ(PlayerHandle[3], VGet(35.0f * DX_PI_F / 180.0f, 180.0f * DX_PI_F / 180.0f, 0.0f));
		MV1DrawModel(PlayerHandle[3]);
		PlayAnime(PlayerHandle[3], 4, 4, 0.5f);
		break;


	case 3:
		SetFontSize(128);
		DrawString(500, 10, "ルール説明:目次", GetColor(255, 255, 255));
		SetFontSize(48);
		DrawString(700, 300, "1 ：ゲームの目標", GetColor(255, 255, 255));
		DrawString(700, 400, "2 :各種フェーズ", GetColor(255, 255, 255));
		DrawString(700, 500, "3 :カードの効果", GetColor(255, 255, 255));
		DrawString(700, 600, "4 :マスの効果", GetColor(255, 255, 255));
		DrawString(700, 700, "5 :戦闘", GetColor(255, 255, 255));
		DrawString(700, 800, "6 :ショップ", GetColor(255, 255, 255));
		break;


	case 4:
		SetFontSize(128);
		DrawString(500, 10, "ルール説明:目標", GetColor(255, 255, 255));
		SetFontSize(48);
		DrawString(0, 300, "高スコアを目指してマップを探検するゲームです", GetColor(255, 255, 255));
		break;
	}
}

//戦闘中敵のHPの描画
void EnemyHPDraw(Enemy BattleEnemy)
{
	if (HPHandle == NULL)
	{
		HPHandle = LoadGraph("Material/EnemyHP.png");
	}
	int Hight = 0;
	switch (BattleEnemy.GetNum())
	{
	case 0:Hight = 1;
		break;
	case 1:Hight = 5;
		break;
	case 5:Hight = 4;
		break;
	case 6:Hight = 1;
	} 
	float enemyHP = BattleEnemy.GetHP();
	float enemyMaxHP = BattleEnemy.GetMaxHP();
	if (1125.0f + (220.0f * (enemyHP / enemyMaxHP)) >= 1125)
	{
		DrawBoxAA(1125.0f, 500.0f - 50.0f * Hight, 1125.0f + (220.0f * (enemyHP / enemyMaxHP)), 530.0f - 50.0f * Hight, GetColor(255, 0, 0), TRUE);
	}
	DrawExtendGraph(1045, 480 - 50 * Hight, 1185, 550 - 50 * Hight, HPHandle, TRUE);
}

void DrawBattle(Enemy enemy)
{
	SetCameraPositionAndTarget_UpVecY(VGet(470.0f, 240.0f, -480.0f), VGet(320.0f, 240.0f, 0.0f));

	MV1DrawModel(BattleFiledHandle);

	MV1SetPosition(EnemyHandle[RandomEnemy], VGet(320, 0, 500));
	MV1SetPosition(EnemyHandle[4], VGet(300, -80, 1200));
	MV1DrawModel(EnemyHandle[RandomEnemy]);

	MV1SetRotationXYZ(PlayerHandle[1], VGet(0.0f, 180.0f * DX_PI_F / 180.0f, 0.0f));
	MV1SetPosition(PlayerHandle[1], VGet(230, -100, 200));
	MV1DrawModel(PlayerHandle[1]);
	if (RandomEnemy != 4)EnemyHPDraw(enemy);
	if (player.getAnime2())
	{
		PlayAnime(PlayerHandle[1], 1, 1, 1);
	}
	if (isEnemyAnime)
	{
		PlayAnime(EnemyHandle[RandomEnemy], enemy.GetAnimeIndex(), 5, 1);
	}
	DrawCircle(1550, 850, 150, GetColor(255, 99, 71), TRUE);
	DrawExtendGraph(1450, 750, 1650, 950, Bottomicom[1], TRUE);
	DrawCircle(350, 850, 150, GetColor(99, 71,255), TRUE);
}

//戦闘をするかどうかの確認画面
void choiceBattle()
{
	if (PauseFade[0] == 0)
	{
		PauseFade[1] -= 18;
		PauseFade[2] -= 10;
		PauseFade[3] += 18;
		PauseFade[4] += 10;
		if (PauseFade[1] < 0)
		{
			PauseFade[1] = 0;
		}
		if (PauseFade[2] < 0)
		{
			PauseFade[2] = 0;
		}
		if (PauseFade[3] > 1920)
		{
			PauseFade[3] = 1920;
		}
		if (PauseFade[4] > 1080)
		{
			PauseFade[4] = 1080;
		}
		if (PauseFade[1] < 1 && PauseFade[4] >1079)
		{
			PauseFade[0] = 1;
		}
	}
	if (PauseFade[0] >= 2)
	{
		PauseFade[1] += 18;
		PauseFade[2] += 10;
		PauseFade[3] -= 18;
		PauseFade[4] -= 10;
		if (PauseFade[1] > 960)
		{
			PauseFade[1] = 960;
		}
		if (PauseFade[2] > 540)
		{
			PauseFade[2] = 540;
		}
		if (PauseFade[3] < 960)
		{
			PauseFade[3] = 960;
		}
		if (PauseFade[4] < 540)
		{
			PauseFade[4] = 540;
		}
		if (PauseFade[1] > 950 && PauseFade[4] < 550)
		{
			if (PauseFade[0] == 2)phase = phasememory;
			else player.setBattle(true);
			PauseFade[0] = 0;
		}
	}
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 220);
	DrawBox(PauseFade[1], PauseFade[2], PauseFade[3], PauseFade[4], GetColor(0, 0, 0), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	if (PauseFade[0] == 1)
	{
		SetFontSize(88);
		DrawString(300, 100, "戦闘に入ろうとしています", GetColor(255, 255, 255));
		DrawExtendGraph(1500, 50, 1700, 250, IconHandle[17], TRUE);
		SetFontSize(28);
		DrawString(1500, 250, "ここをクリックで\n戦闘のヒント", GetColor(255, 255, 255));
		SetFontSize(48);

		//？をクリックでヘルプ表示
		if (MousePosition(1500, 1700, 50, 250))
		{
			if ((GetMouseInput() & MOUSE_INPUT_LEFT) == 1)
			{
				DrawString(300, 300, "戦闘中は 攻撃　か　逃げる　を選択できます", GetColor(255, 255, 255));
				DrawString(300, 400, "攻撃はプレイヤーの攻撃力分のダメージを与えます", GetColor(255, 255, 255));
				DrawString(300, 500, "攻撃後、敵の攻撃を受けます", GetColor(255, 255, 255));
				DrawString(300, 600, "敵を倒すと、敵に応じてお金やスコア、財宝などが貰えます", GetColor(255, 255, 255));
				DrawString(300, 700, "戦闘終了時、プレイヤーの攻撃力が1になります", GetColor(255, 255, 255));
				DrawString(300, 800, "逃げると戦闘を終了します", GetColor(255, 255, 255));
			}
			else
			{
				DrawString(300, 350, "プレイヤー攻撃力", GetColor(255, 255, 255));
				DrawFormatString(300, 500, GetColor(255, 255, 255), "戦闘する敵: %s", EnemyName[RandomEnemy], GetColor(0, 0, 0));
				if (player.getDamege() >= 8)
				{
					DrawExtendGraph(700, 300, 800, 400, IconHandle[16], TRUE);
					SetFontSize(68);
					DrawFormatString(400, 350, GetColor(255, 255, 255), "x%d", player.getDamege(), GetColor(0, 0, 0));
					SetFontSize(48);
				}
				else
				{
					for (int i = 0; i < player.getDamege(); i++)
					{
						DrawExtendGraph(730 + 100 * i, 325, 830 + 100 * i, 425, IconHandle[16], TRUE);
					}
				}
				if(FlameHandle==NULL)FlameHandle = LoadGraph("Material/window.png");
				DrawExtendGraph(1450, 750, 1650, 950, FlameHandle, TRUE);
				DrawExtendGraph(1450, 750, 1650, 950, Bottomicom[1], TRUE);
				DrawExtendGraph(200, 750, 500, 950, FlameHandle, TRUE);
			}
		}
		else
		{
			DrawString(300, 350, "プレイヤー攻撃力", GetColor(255, 255, 255));
			DrawFormatString(300, 500, GetColor(255, 255, 255), "戦闘する敵: %s", EnemyName[RandomEnemy], GetColor(0, 0, 0));
			if (player.getDamege() >= 8)
			{
				DrawExtendGraph(700, 300, 800, 400, IconHandle[16], TRUE);
				SetFontSize(68);
				DrawFormatString(400, 350, GetColor(255, 255, 255), "x%d", player.getDamege(), GetColor(0, 0, 0));
				SetFontSize(48);
			}
			else
			{
				for (int i = 0; i < player.getDamege(); i++)
				{
					DrawExtendGraph(730 + 100 * i, 325, 830 + 100 * i, 425, IconHandle[16], TRUE);
				}
			}
			DrawExtendGraph(1425, 725, 1675, 975, FlameHandle, TRUE);
			DrawExtendGraph(1450, 750, 1650, 950, IconHandle[20], TRUE);
			DrawExtendGraph(250, 725, 500, 975, FlameHandle, TRUE);
			DrawExtendGraph(275, 750, 475, 950, IconHandle[19], TRUE);
		}

	}
}

//ヘルプの表示
void GameExplanation()
{
	if (ExplanationHandle[0] == NULL)
	{
		ExplanationHandle[0] = LoadGraph("Material/Carsol.png");
		ExplanationHandle[1] = LoadGraph("Material/Work.png");
		ExplanationHandle[2] = LoadGraph("Material/Battle.png");
	}
	if (PauseFade[0] == 0)
	{
		PauseFade[1] -= 18;
		PauseFade[2] -= 10;
		PauseFade[3] += 18;
		PauseFade[4] += 10;
		if (PauseFade[1] < 0)
		{
			PauseFade[1] = 0;
		}
		if (PauseFade[2] < 0)
		{
			PauseFade[2] = 0;
		}
		if (PauseFade[3] > 1920)
		{
			PauseFade[3] = 1920;
		}
		if (PauseFade[4] > 1080)
		{
			PauseFade[4] = 1080;
		}
		if (PauseFade[1] < 1 && PauseFade[4] >1079)
		{
			PauseFade[0] = 1;
		}
	}
	if (PauseFade[0] == 6)
	{
		PauseFade[1] += 18;
		PauseFade[2] += 10;
		PauseFade[3] -= 18;
		PauseFade[4] -= 10;
		if (PauseFade[1] > 960)
		{
			PauseFade[1] = 960;
		}
		if (PauseFade[2] > 540)
		{
			PauseFade[2] = 540;
		}
		if (PauseFade[3] < 960)
		{
			PauseFade[3] = 960;
		}
		if (PauseFade[4] < 540)
		{
			PauseFade[4] = 540;
		}
		if (PauseFade[1] > 950 && PauseFade[4] < 550)
		{
			PauseFade[0] = 0;
			isExplanation = false;
		}
	}
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 220);
	DrawBox(PauseFade[1], PauseFade[2], PauseFade[3], PauseFade[4], GetColor(0, 0, 0), TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	SetFontSize(88);
	switch (PauseFade[0])
	{
	case 1:
		DrawFormatString(500, 0, GetColor(255, 255, 255), "1/5 : ゲームの目標", GetColor(0, 0, 0));
		SetFontSize(48);
		DrawFormatString(0, 150, GetColor(255, 255, 255), "ここをクリックで戻る", GetColor(0, 0, 0));
		DrawFormatString(100, 250, GetColor(255, 255, 255), "マップ上に落ちている財宝を拾ったり\n遭遇した敵を倒してスコアを稼ごう！", GetColor(0, 0, 0));
		DrawFormatString(100, 500, GetColor(255, 255, 255), "移動してマスに入ると戦闘や財宝を拾えることがあるぞ！", GetColor(0, 0, 0));
		DrawFormatString(100, 750, GetColor(255, 255, 255), "財宝は持って帰らないとスコアにならないぞ！\n持って帰る時はマップの最初の位置に戻って右に移動しよう！", GetColor(0, 0, 0));
		DrawTriangle(1450, 0, 1450, 100, 1500, 50, GetColor(255, 255, 255), TRUE);
		break;
	case 2:
		DrawFormatString(500, 0, GetColor(255, 255, 255), "2/5 : カードの使い方", GetColor(0, 0, 0));
		SetFontSize(48);
		DrawFormatString(0, 150, GetColor(255, 255, 255), "ここをクリックで戻る", GetColor(0, 0, 0));
		DrawFormatString(100, 250, GetColor(255, 255, 255), "カードをドラッグ＆ドロップ！", GetColor(0, 0, 0));
		DrawFormatString(100, 500, GetColor(255, 255, 255), "カードを使うと即座に効果を獲るぞ！", GetColor(0, 0, 0));
		DrawFormatString(100, 750, GetColor(255, 255, 255), "HPバーの下にある？の数だけカードを使えるぞ！", GetColor(0, 0, 0));
		DrawTriangle(1450, 0, 1450, 100, 1500, 50, GetColor(255, 255, 255), TRUE);
		DrawTriangle(450, 0, 450, 100, 400, 50, GetColor(255, 255, 255), TRUE);
		ExplanationAnime[0] += 2;
		if (ExplanationAnime[0] >= 300)
		{
			DrawExtendGraph(1400, 550, 1650, 930, ExplanationHandle[1], TRUE);
			DrawExtendGraph(1500, 700, 1600, 800, ExplanationHandle[0], TRUE);
		}
		else
		{
			DrawExtendGraph(1400, 550 - ExplanationAnime[0], 1650, 930 - ExplanationAnime[0], ExplanationHandle[1], TRUE);
			DrawExtendGraph(1500, 700 - ExplanationAnime[0], 1600, 800 - ExplanationAnime[0], ExplanationHandle[0], TRUE);
		}
		if (ExplanationAnime[0] >= 400)
		{
			ExplanationAnime[0] = 0;
		}
		break;
	case 3:
		DrawFormatString(500, 0, GetColor(255, 255, 255), "3/5 : カードの効果", GetColor(0, 0, 0));
		SetFontSize(48);
		DrawFormatString(0, 150, GetColor(255, 255, 255), "ここをクリックで戻る", GetColor(0, 0, 0));
		DrawFormatString(100, 250, GetColor(255, 255, 255), "カードには効果があるぞ！", GetColor(0, 0, 0));
		DrawFormatString(100, 500, GetColor(255, 255, 255), "移動をしたいときは\n「移動力」を持つカードを", GetColor(0, 0, 0));
		DrawFormatString(100, 700, GetColor(255, 255, 255), "自分を強化したいときは\n「攻撃力」を持つカードを使おう！", GetColor(0, 0, 0));
		DrawFormatString(100, 950, GetColor(255, 255, 255), "その他にも効果はあるぞ！カーソルを合わせて確認しよう！", GetColor(0, 0, 0));
		DrawTriangle(1450, 0, 1450, 100, 1500, 50, GetColor(255, 255, 255), TRUE);
		DrawTriangle(450, 0, 450, 100, 400, 50, GetColor(255, 255, 255), TRUE);
		SetFontSize(28);
		DrawFormatString(950, 300, GetColor(255, 255, 255), "移動力を持つカード例", GetColor(0, 0, 0));
		DrawExtendGraph(1000, 350, 1250, 730, ExplanationHandle[1], TRUE);
		DrawFormatString(1350, 300, GetColor(255, 255, 255), "攻撃力を持つカード例", GetColor(0, 0, 0));
		DrawExtendGraph(1400, 350, 1650, 730, ExplanationHandle[2], TRUE);
		SetFontSize(48);
		break;
	case 4:
		DrawFormatString(500, 0, GetColor(255, 255, 255), "4/5 : マスの移動", GetColor(0, 0, 0));
		SetFontSize(48);
		DrawFormatString(0, 150, GetColor(255, 255, 255), "ここをクリックで戻る", GetColor(0, 0, 0));
		DrawFormatString(100, 250, GetColor(255, 255, 255), "移動効果のあるカードを使うと移動先を選ぶ画面になるぞ！", GetColor(0, 0, 0));
		DrawFormatString(100, 500, GetColor(255, 255, 255), "HPバーの下にある靴の数だけ移動できるぞ！", GetColor(0, 0, 0));
		DrawFormatString(100, 700, GetColor(255, 255, 255), "画面右下の十字矢印をクリックすることで方向を選択できるぞ", GetColor(0, 0, 0));
		DrawTriangle(1450, 0, 1450, 100, 1500, 50, GetColor(255, 255, 255), TRUE);
		DrawTriangle(450, 0, 450, 100, 400, 50, GetColor(255, 255, 255), TRUE);
		break;
	case 5:
		DrawFormatString(500, 0, GetColor(255, 255, 255), "5/5 : ショップ", GetColor(0, 0, 0));
		SetFontSize(48);
		DrawFormatString(0, 150, GetColor(255, 255, 255), "ここをクリックで戻る", GetColor(0, 0, 0));
		DrawFormatString(100, 250, GetColor(255, 255, 255), "画面右上のカートからショップに移動できるぞ！", GetColor(0, 0, 0));
		DrawFormatString(100, 500, GetColor(255, 255, 255), "ショップでは、新しいカードを入手できるぞ！", GetColor(0, 0, 0));
		DrawFormatString(100, 700, GetColor(255, 255, 255), "敵を倒したり、持っている財宝を売って自分だけの戦略を増やそう！", GetColor(0, 0, 0));
		DrawTriangle(450, 0, 450, 100, 400, 50, GetColor(255, 255, 255), TRUE);
		break;
	}
	
}