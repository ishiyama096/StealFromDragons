#include "project.h"
#include "InGame.h"
#include "DrawScreen.h"
#include "Treasure.h"
#include "MAPEffect.h"

//フラグ関係
bool isStartGame  = true;
bool isStartPhase = true;
bool isGameClear  = false;
bool isFinishFade = false;
bool isDrawMove   = false;
bool isDragNow    = false;
bool isEnemyAnime = false;
bool isMassEffect = false;

//システム用変数
int MoveDirection    = 0;
int LookCard         = 0;
int DiceNum          = 0;
int RandomCard       = 0;
int RandomEnemy      = 0;
int CanMoveNum       = 0;
int SelectableNumber = 0;
int Score            = 0;
int DrawNum          = 0;
int DeckMax          = 8;
int DeckNow          = 0;
int EnemyCounter = 0;
int MouseX;
int MouseY;
Phase phasememory;

//レベルデザイン
int MaxSelect        = 3;
int worldLevel = 0;

//マップの配列と、マップの座標を紐づけるための配列
int Map[MAPMAXVertical][MAPMAXHorizontal];
int MapPos[MAPMAXVertical][MAPMAXHorizontal];

//各種配列
int HandOfCard[7][2];
int PlayerPiece[4]{ 0, 0 ,0 ,0 };
int HaveTreasure[100];
int Deck[255];
int HandCardHandle[7]{ 0,0,0,0,0,0,0 };
int ShopCardHandle[8];
int EnemyHandle[EnemyVariation];

//効果説明、敵のオブジェクトのパスをまとめた配列
const char* CardExplanation[CardVariation]
{
	"カードを１枚引く\nHPを１増やす",
	"音 +2\n確率で財宝 [宝石] を獲得する\n所持金を1増やす",
	"音 +1\n次のモンスターの攻撃を受けない",
	"攻撃力 +1",
	"移動力 +2\n音 +1",
	"ランダムな位置にワープする",
	"移動力　+1",
	"カードを２枚引く\n所持金を1増やす",
	"攻撃力 +2",
	"移動力 +2\nHPを2増やす\nターン終了時1ダメージ\nこのターン中、戦闘が起きない",
	"攻撃力 +3\n次のモンスターの攻撃を受けない\nHPを5増やす\n3ターンの間、ターン終了時1ダメージ",
	"使用時、何かが起こる",
	"音 +1",
	"音+3\nカードを１枚引く\n敵を呼び出す\n戦闘中なら攻撃力 +6",
	"攻撃力+5\nHPを1増やす\nカードを１枚引く",
	"出現する敵が強くなる。\n攻撃力+1"
};

const char* EnemyPath[EnemyVariation]
{
	"Material/goblin.mv1",
	"Material/stonegolem.mv1",
	"Material/FBM/Blocker.mv1",
	"Material/FBM/Tubomi.mv1",
	"Material/FBM/Dragon.mv1",
	"Material/FBM/Deathworm.mv1",
	"Material/FBM/Jack.mv1",
	"Material/FBM/Fish.mv1"
};



Phase phase;
VECTOR CameraPos;

Card card[CardVariation];
Enemy enemy[EnemyVariation];
Player player;

//ゲーム内の処理
void InGameScreen()
{
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	//ゲームの初期化
	if (isStartGame) StartGame();

	//インゲーム内サイクル
	if (!isGameClear)
	{
		//各フェーズの処理管理
		switch (phase)
		{
		case InCard:
			//ターンの開始時に前回ターンの残り物を初期化
			if (ClickOperation() && isFinishFade && !isStartPhase)
			{
				DeleteHandle();
				for (int i = 0; i < 7; i++)
				{
					HandOfCard[i][0] = 0;
					HandOfCard[i][1] = 0;
				}
				LookCard = 0;
				DiceNum = GetRand(5);
				MaxSelect = DiceNum + 1;
				if (MaxSelect > 3)MaxSelect = 3;
				InHandCard(true);
				ShopSet();
				phase = ChoiceCard;
				SelectableNumber = 0;
				DrawNum = 0;
				isStartPhase = true;
				for (int i = 0; i < 6; i++)
				{
					HandCardHandle[i] = 0;
				}
			}
			break;

			//カード選択フェーズの処理
		case ChoiceCard:
			if (!isStartPhase)CardChoise();
			break;

			//カードの効果処理のフェーズ
		case EffectCard:
			if (!isStartPhase)EffectProcess();
			break;

			//カード購入フェーズの処理
		case ShoppingCard:
			UseShop();
			break;

			//宝入手処理のフェーズ
		case GetTresure:
			if (ClickOperation())
			{
				Click++;
			}
			if (Click >= 2)
			{
				player.setGetTresure(false);
				Click = 0;
				phase = EffectCard;
			}
			break;
		case Pause:
			PauseController();
			break;

		     //戦闘フェーズの処理
		case Battle:
			if (player.getBattle())
			{
				BattleSystem();
			}
			else
			{
				if (MousePosition(1400, 1700, 700, 1000))
				{
					if (ClickOperation())
					{
						PauseFade[0] = 3;
					}
				}
				if (MousePosition(200, 500, 700, 1000))
				{
					if (ClickOperation())
					{
						PauseFade[0] = 2;
					}
				}
			}
			break;
		}

		//HPが0の時ゲームを終了する
		if (player.getHP() <= 0) isGameClear = true;

		//音が5以上の時ドラゴンブレスを発動する
		if (player.getSound() >= 5) DragonBreath();

		//クリックするたびエフェクトを表示
		if (ClickOperation())
		{
			BottomDown = false;
			ClickTimeX = MouseX;
			ClickTimeY = MouseY;

			isClickDraw = true;
		}
	}
	else
	{
		if (ClickOperation())
		{
			DeleteHandle();
			screen = HighScore;
		}
		
	}
	if ((GetMouseInput() & MOUSE_INPUT_RIGHT) != 0)
	{
		if(phase!=Pause)phasememory = phase;
		phase = Pause;
	}
	//プレイヤーの移動処理
	PlayerMovement();

	//ゲーム全体の描画処理
	DrowScreen(enemy[RandomEnemy]);
}

//手札を入れ替えるための関数
void InHandCard(bool incard)
{
	//ターン開始時にカードを引く
	if (incard)
	{
		for (int i = 0; i < DiceNum + 1; i++)
		{
			HandOfCard[i][0] = card[Deck[DeckNow]].getNum();
			DeckNow += 1;

			//山札が0なら買ったカードを含めて山札を再生成する
			if (DeckNow >= DeckMax)
			{
				DeckMax += BuyCard;
				BuyCard = 0;
				DeckReset();
			}
		}
	}

	//カードの効果によってカードを引く
	else
	{
		
		for (int i = 0; i < DrawNum; i++)
		{
			bool isDraw = false;
			for (int j = 0; j < 6; j++)
			{
				if (HandOfCard[j][0] == 0 && !isDraw)
				{
					HandOfCard[j][0] = card[Deck[DeckNow]].getNum();
					DeckNow += 1;
					isDraw = true;
				}
			}
			if (DeckNow >= DeckMax)
			{
				DeckReset();
				break;
			}
		}
	}
}

//キー操作制御用の関数
void CardChoise()
{
	//カードをドラッグしていないなら現在カーソルが有っているカードに選択を合わせる
	if (isDragNow == false)
	{
		for (int i = 0; i < 6; i++)
		{
			if (MousePosition(20 + 200 * i, 200 + 200 * i, 580, 1080))
			{
				LookCard = i;
			}
			else if(MouseY < 580)
			{
				LookCard = 7;
			}
		}
	}

	//選択中のカードがこのターン使用されていなければ、ドラッグ状態に切り替える
	if (HandOfCard[LookCard][0] != 0 && MouseY >= 580 && isDragCard() && !isExplanation)
	{
		if (HandOfCard[LookCard][1] == 0)
		{
			if (SelectableNumber != MaxSelect)
			{
				HandOfCard[LookCard][1] = 1;
				SelectableNumber += 1;
				isDragNow = true;
			}
		}
	}

	//ドラッグ状態かつ、一定以上の高さでない場所で離された場合ドラッグ状態を解除
	if (HandOfCard[LookCard][0] != 0 && MouseY >= 580 && !isDragCard() && isDragNow && !isExplanation)
	{
		if (HandOfCard[LookCard][1] == 1)
		{
			HandOfCard[LookCard][1] = 0;
			SelectableNumber -= 1;
			isDragNow = false;
		}
	}

	//ゲームの説明を表示
	if (MousePosition(0, 600, 125, 175))
	{
		if (ClickOperation())
		{
			if (PauseFade[0] == 0)
			{
				isExplanation = true;
			}
			else
			{
				PauseFade[0] = 6;
			}
		}
	}
	else if (MousePosition(1450, 1500, 0, 100))
	{
		if (ClickOperation())
		{
			PauseFade[0] += 1;
			if (PauseFade[0] > 5)PauseFade[0] = 5;
		}
	}
	else if (MousePosition(400, 450, 0, 100))
	{
		if (ClickOperation())
		{
			PauseFade[0] -= 1;
			if (PauseFade[0] < 0)PauseFade[0] = 1;
		}
	}

	//ショップフェーズへ移行
	if (MousePosition(1700,1850,50,200) && ClickOperation() && !isExplanation)
	{
		phase = ShoppingCard;
		shopState = Standby;
	}

	//選択したカードを一定以上の高さで離したとき、カードの効果を実行
	if (MouseY < 580 && isDragNow && !isDragCard() && !isExplanation)
	{
		int effectcard = HandOfCard[LookCard][0] - 1;
		card[effectcard].getEffect();
		HandOfCard[LookCard][1] = 2;
		isDragNow = false;
		if (CanMoveNum > 0 || (player.getBattle() && player.getDamege() > 0) && !isExplanation)
		{
			phase = EffectCard;
			isStartPhase = true;
		}
		else if (SelectableNumber >= MaxSelect && !isExplanation)
		{
			player.BattleDamege();
			player.DoTDamege();
			player.setCovert(false);
			phase = InCard;
			
			isEnemyAnime = true;
			isStartPhase = true;
		}

	}
}

//カード効果処理の関数
void EffectProcess()
{
	isDrawMove = true;

	//プレイヤーのアニメーションに合わせた攻撃処理
	if (player.getAttack() && !player.getAnime2())
	{
		if (player.getBattle() && player.getDamege() > 0)
		{
			if (MousePosition(1500, 1900, 500, 750) && ClickOperation())
			{
				enemy[RandomEnemy].decreaseHP();
				player.setAnime2(true);
			}
		}
		else player.setAttack(false);
	}

	//敵のHPが0かつ、アニメーションが終わった時敵の撃破ボーナスを得て、通常画面へ戻る
	if (enemy[RandomEnemy].GetHP() <= 0 && !player.getAnime2() && player.getBattle())
	{
		enemy[RandomEnemy].GetEffect();
		Map[PlayerPiece[1]][PlayerPiece[0]] = 3;
		player.setBattle(false);
		EnemyCounter += 1;
	}

	//アニメーションに合わせた移動
	if (!player.getAnime1())
	{
		switch (direction)
		{
		case right:
			if      (MouseX >= 1580 && MouseX <= 1680 && MouseY > 920 && MouseY < 1020 && ClickOperation())MovePlayer(3, 1);
			else if (MouseX >= 1580 && MouseX <= 1680 && MouseY > 720 && MouseY < 820 && ClickOperation()) MovePlayer(1, 3);
			else if (MouseY >= 820 && MouseY <= 920 && MouseX > 1680 && MouseX < 1780 && ClickOperation()) MovePlayer(2, 0);
			else if (MouseY >= 820 && MouseY <= 920 && MouseX > 1480 && MouseX < 1580 && ClickOperation()) MovePlayer(4, 2);
			break;
		case left:
			if      (MouseX >= 1580 && MouseX <= 1680 && MouseY > 920 && MouseY < 1020 && ClickOperation())MovePlayer(1, 3);
			else if (MouseX >= 1580 && MouseX <= 1680 && MouseY > 720 && MouseY < 820 && ClickOperation()) MovePlayer(3, 1);
			else if (MouseY >= 820 && MouseY <= 920 && MouseX > 1680 && MouseX < 1780 && ClickOperation()) MovePlayer(4, 2);
			else if (MouseY >= 820 && MouseY <= 920 && MouseX > 1480 && MouseX < 1580 && ClickOperation()) MovePlayer(2, 0);
			break;
		case forward:
			if (MouseX >= 1580 && MouseX <= 1680 && MouseY > 920 && MouseY < 1020)
			{
				if (ClickOperation())MovePlayer(4, 2);
			}
			else if (MouseX >= 1580 && MouseX <= 1680 && MouseY > 720 && MouseY < 820)
			{
				if (ClickOperation())MovePlayer(2, 0);
			}
			else if (MouseY >= 820 && MouseY <= 920 && MouseX > 1680 && MouseX < 1780)
			{
				if (ClickOperation())MovePlayer(3, 1);
			}
			else if (MouseY >= 820 && MouseY <= 920 && MouseX > 1480 && MouseX < 1580)
			{
				if (ClickOperation())MovePlayer(1, 3);
			}
			break;
		case back:
			break;
		}
	}
	
	//戦闘、または移動の処理が終わった時カードを引くフェーズに移行
	if (!player.getAttack() && CanMoveNum <= 0 && !player.getAnime1() && !player.getAnime2())
	{
		isDrawMove = false;
		if (SelectableNumber < MaxSelect)
		{
			phase = ChoiceCard;
			isStartPhase = true;
		}
		else
		{
			player.BattleDamege();
			player.DoTDamege();
			player.setCovert(false);
			isEnemyAnime = true;
			phase = InCard;
			isStartPhase = true;
		}
	}
}

//ゲームの初期化用の変数
void StartGame()
{
	Variableinitialization();
	//全カード番号の初期化
	for (int i = 0; i < CardVariation; i++)card[i].setNum(i + 1);

	//全敵の初期化
	for (int i = 0; i < EnemyVariation; i++)enemy[i].setNum(i);

	//マップの初期化
	for (int i = 0; i < MAPMAXHorizontal; i++)
	{
		for (int j = 0; j < MAPMAXVertical; j++)
		{
			Map[j][i] = MapDate[j][i];
		}
	}
	for (int i = 0; i < MAPMAXHorizontal; i++)
	{
		for (int j = 0; j < MAPMAXVertical; j++)
		{
			MapPos[j][i] = 100;
		}
	}
	//手札の初期化
	for (int i = 0; i < 7; i++)HandOfCard[i][0] = 0;

	for (int i = 0; i < 100; i++)HaveTreasure[i] = 100;

	for (int i = 0; i < DeckMax; i++)Deck[i] = 0;

	for (int i = 0; i < 25; i++)
	{
		if (IconHandle[i] == NULL)
		{
			IconHandle[i] = LoadGraph(IconPath[i]);
		}
	}
	//カード効果の初期化
	SetCardEffectNumber();
	DeckReset();
	PositionSetting();

	if (PlayerHandle[0] == NULL)
	{
		PlayerHandle[0] = MV1LoadModel("Material/WalkingPlayer.mv1");
		MV1SetShapeRate(PlayerHandle[0], 4, 1);
		MV1SetScale(PlayerHandle[0], VGet(2.5f, 2.5f, 2.5f));

		AnimeAttachIndex[0] = MV1AttachAnim(PlayerHandle[0], 1, -1, FALSE);

		PlayerHandle[1] = MV1LoadModel("Material/AttackPlayer.mv1");
		MV1SetShapeRate(PlayerHandle[1], 4, 1);
		MV1SetScale(PlayerHandle[1], VGet(2.5f, 2.5f, 2.5f));

		AnimeAttachIndex[1] = MV1AttachAnim(PlayerHandle[1], 1, -1, FALSE);

		PlayerHandle[3] = MV1LoadModel("Material/Thinking.mv1");
		MV1SetShapeRate(PlayerHandle[3], 4, 1);
		MV1SetShapeRate(PlayerHandle[3], 10, 1);
		MV1SetShapeRate(PlayerHandle[3], 11, 1);
		MV1SetScale(PlayerHandle[3], VGet(2.5f, 2.5f, 2.5f));
		MV1SetRotationXYZ(PlayerHandle[3], VGet(0.0f, 330.0f * DX_PI_F / 180.0f, 0.0f));

		AnimeAttachIndex[4] = MV1AttachAnim(PlayerHandle[3], 1, -1, FALSE);

		MapHandle[0] = MV1LoadModel("Material/Map.mv1");
		MV1SetPosition(MapHandle[0], VGet(-16250, -10, -29000));

		MapHandle[1] = MV1LoadModel("Material/Cave.mv1");

		BattleFiledHandle = MV1LoadModel("Material/BattleFiled.mv1");
		MV1SetPosition(BattleFiledHandle, VGet(-15150, -900, 21400));
		MV1SetRotationXYZ(BattleFiledHandle, VGet(0.0f, 90.0f * DX_PI_F / 180.0f, 0.0f));
		ClickEffectHandle = LoadGraph("Material/ClickEffect.png");

		Bottomicom[0] = LoadGraph("Material/Shop.png");
		Bottomicom[1] = LoadGraph("Material/BattleBottom.png");
	}
 }

//カードの初期化用関数
void SetCardEffectNumber()
{
	card[0].setEffect(1, 0, 0, 0, 1, 1);//休憩
	card[1].setEffect(0, 0, 0, 1, 0, 1);//採掘
	card[2].setEffect(0, 0, 0, 1, 0, 0);//盾
	card[3].setEffect(0, 1, 0, 0, 0, 2);//攻撃
	card[4].setEffect(0, 0, 2, 1, 0, 2);//走る
	card[5].setEffect(0, 0, 0, 0, 0, 0);//抜け道
	card[6].setEffect(0, 0, 1, 0, 0, 3);//歩く
	card[7].setEffect(2, 0, 0, 0, 0, 0);//次の一手
	card[8].setEffect(0, 2, 0, 0, 0, 0);//剣
	card[9].setEffect(0, 0, 3, 0, 2, 0);//逃げの一手
	card[10].setEffect(0, 3, 0, 0, 3, 0);//背水の陣
	card[11].setEffect(0, 0, 0, 0, 0, 0);//パンドラの箱
	card[12].setEffect(0, 0, 0, 1, 0, 0);//叫ぶ
	card[13].setEffect(1, 0, 0, 3, 0, 0);//狂戦士の心得
	card[14].setEffect(1, 5, 0, 0, 1, 0);//英傑の剣
	card[15].setEffect(0, 1, 0, 0, 0, 0);//狂暴化

	setCardCost();
	TresureSet();
	setEnemySetting();
}

void setCardCost()
{
	card[0].setCost(5);
	card[1].setCost(2);
	card[2].setCost(2);
	card[3].setCost(1);
	card[4].setCost(1);
	card[5].setCost(2);
	card[6].setCost(1);
	card[7].setCost(3 );
	card[8].setCost(3);
	card[9].setCost(4);
	card[10].setCost(4);
	card[11].setCost(10);
	card[12].setCost(1);
	card[13].setCost(8);
	card[14].setCost(10);
	card[15].setCost(3);
}

void setEnemySetting()
{
	//体力と攻撃力の設定
	enemy[0].setEffect(2, 2, false,0);//ゴブリン
	enemy[1].setEffect(8, 3, false,1);//ゴーレム
	enemy[2].setEffect(4, 1, false,0);//ブロッカー
	enemy[3].setEffect(2, 1, false,0);//つぼみ
	enemy[4].setEffect(25, 5, false, 2);//ドラゴン
	enemy[5].setEffect(6, 2, false, 1);//デスワーム
	enemy[6].setEffect(8, 0, false, 1);//ジャック
	enemy[7].setEffect(1, 1, false, 0);//フィッシュ

	//ハンドルにモデルを入れる+各向き調整+アニメーションのアタッチ
	enemy[0].EnemyHandleSet(0,1,0.5);
	enemy[1].EnemyHandleSet(0,0, 0.5);
	enemy[2].EnemyHandleSet(0,1, 0.5);
	enemy[3].EnemyHandleSet(0,1, 0.5);
	enemy[4].EnemyHandleSet(0, 0, 1.8f);
	enemy[5].EnemyHandleSet(0, 0, 0.3);
	enemy[6].EnemyHandleSet(0, 0, 0.5);
	enemy[7].EnemyHandleSet(0, 0, 0.5);
}

//ハイスコア並べ替えの関数
void ScoreSort()
{
	for (int i = 0; i < 3; i++)
	{
		if (HighScoreKeep[i] < Score)
		{
			int KeepNum = HighScoreKeep[i];
			HighScoreKeep[i] = Score;
			Score = KeepNum;
		}
	}
}

//ドラゴンブレス判定の関数
void DragonBreath()
{
	for (int i = 0; i < player.getSound(); i++)
	{
		int randomdamege = GetRand(1);
		if (randomdamege == 0)player.setHP(-1);
	}
	player.setSound(-player.getSound());
}

//山札の入れ替え
void DeckReset()
{
	DeckNow = 0;
	for (int i = 0; i < CardVariation; i++)
	{
		card[i].setRest();
	}
	for (int i = 0; i < DeckMax; i++)
	{
		RandomCard = GetRand(CardVariation - 1);
		while (card[RandomCard].getRest() < 0)
		{
			RandomCard = GetRand(CardVariation - 1);
		}
		Deck[i] = RandomCard;
	}
}

//マップのマスと、VECTOR座標の紐づけ
void PositionSetting()
{
	int PosNum = 0;
	for (int i = 0; i < MAPMAXVertical; i++)
	{
		for (int j = 0; j < MAPMAXHorizontal; j++)
		{
			if (Map[i][j] != 0 && Map[i][j] != 1)
			{
				MapPos[i][j] = PosNum;
				PosNum += 1;
			}
		}
	}
}

//現在カードをドラッグしているかの判定
bool isDragCard()
{
	if ((GetMouseInput() & MOUSE_INPUT_LEFT) == 1)
	{
		return true;
	}
	if ((GetMouseInput() & MOUSE_INPUT_LEFT) == 0)
	{
		return false;
	}
	return false;
}

//初期化
void Variableinitialization()
{
	player.PlayerSet(8, 1, 0, 10, 0, false, false, false, true, false, false, false, false);
	isStartGame = false;
	isStartPhase = true;
	isGameClear = false;
	isFinishFade = false;
	isDrawMove = false;
	isDragNow = false;

	//システム用変数
	MoveDirection = 0;
	LookCard = 0;
	DiceNum = 0;
	RandomCard = 0;
	RandomEnemy = 0;
	CanMoveNum = 0;
	SelectableNumber = 0;
	Score = 0;
	DrawNum = 0;
	DeckMax = 8;
	DeckNow = 0;
	FoundNum = 0;
	EnemyCounter = 0;

	//レベルデザイン
	MaxSelect = 3;
	worldLevel = 0;

	//各種配列
	PlayerPiece[0] = 0;
	PlayerPiece[1] = 0;
	PlayerPiece[2] = 0;
	PlayerPiece[3] = 0;

	PauseFade[0] = 0;
	PauseFade[1] = 960;
	PauseFade[2] = 540;
	PauseFade[3] = 960;
	PauseFade[4] = 540;

	phase = InCard;
}

//マウス位置の検知
bool MousePosition(int Xmin, int Xmax, int Ymin, int Ymax)
{
	if (MouseX >= Xmin&& MouseX <= Xmax)
	{
		if (MouseY >= Ymin && MouseY <= Ymax)
		{
			return true;
		}
	}
	return false;
}

//各画像の初期化
void DeleteHandle()
{
	for (int i = 0; i < 7; i++)
	{
		DeleteGraph(HandCardHandle[i]);
	}
	for (int i = 0; i < 8; i++)
	{
		DeleteGraph(ShopCardHandle[i]);
	}
	for (int i = 0; i < FoundNum; i++)
	{
		DeleteGraph(ShopTresureHandle[i]);
	}
}

//プレイヤーを移動させる準備の関数
void MovePlayer(int direction,int rotation)
{
	if (CanMoveNum > 0)
	{
		player.setMove(false);
		MoveDirection = direction;
		MV1SetRotationXYZ(PlayerHandle[0], VGet(0.0f, (90.0f * rotation) * DX_PI_F / 180.0f, 0.0f));
		CanMoveNum -= 1;
	}
}

//各種フェーズのフェード管理
void PauseController()
{
	if (PauseFade[0] == 1)
	{
		if (MousePosition(100, 700, 150, 350))
		{

		}
		else if (MousePosition(100, 700, 450, 650))
		{
			if (ClickOperation())
			PauseFade[0] = 2;
		}
		else if (MousePosition(100, 700, 750, 950))
		{
			if (ClickOperation())
			isGameClear = true;
		}
	}
	if (PauseFade[0] == 3)
	{
		if (MousePosition(700, 1000, 300, 350))
		{
			if (ClickOperation())
				PauseFade[0] = 4;
		}
	}
}

//戦闘処理
void BattleSystem()
{
	if (MousePosition(1400, 1700, 700, 1000) && !player.getAttack())
	{
		if (ClickOperation())
		{
			enemy[RandomEnemy].decreaseHP();
			player.setAttack(true);
			player.setAnime2(true);
		}
	}
	if (MousePosition(200, 500, 700, 1000) && !player.getAttack())
	{
		if (ClickOperation())
		{
			player.setMove(false);
			CanMoveNum++;
			player.setBattle(false);
			phase = EffectCard;
		}
	}
	if (!player.getAnime2() && player.getAttack() && enemy[RandomEnemy].GetHP() > 0)
	{
		if (player.getProtect())player.setProtect(false);
		else player.BattleDamege();
		
		player.setAttack(false);
	}
	if (enemy[RandomEnemy].GetHP() <= 0 && !player.getAnime2())
	{
		enemy[RandomEnemy].GetEffect();
		Map[PlayerPiece[1]][PlayerPiece[0]] = 3;
		player.setBattle(false);
		player.setAttack(false);
		player.setDamege(-player.getDamege() + 1);
		EnemyCounter += 1;
		phase = phasememory;
	}
}
