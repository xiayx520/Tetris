#define _CRT_SECURE_NO_WARNINGS
#include "Tetris.h"
#include<time.h>
#include<stdlib.h>
#include<iostream>
#include "Block.h"
#include<conio.h>
#include<fstream>
#include<mmsystem.h>
#pragma comment(lib,"winmm.lib")
#define MAX_LEVEL 5
#define RECORDER_FILE "recorder.txt"

const int SPEED_NORMAL[MAX_LEVEL] = { 550,500,400,250,200 };
const int SPEED_QUICK = 50;

Tetris::Tetris(int rows, int cols, int left, int top, int blockSize)
{
	this->rows = rows;
	this->cols = cols;
	this->leftMargin = left;
	this->topMargin = top;
	this->blockSize = blockSize;

	for (int i = 0; i < rows; i++)
	{
		vector<int>mapRow;
		for (int j = 0; j < cols; j++)
		{
			mapRow.push_back(0);
		}
		map.push_back(mapRow);
	}
}

void Tetris::init()
{
	mciSendString("play res/bg.mp3 repeat", 0, 0, 0);
	delay = SPEED_NORMAL[0];
	update = false;
	srand(time(NULL));
	//创建窗口
	initgraph(938, 896);
	//加载图片
	loadimage(&imgBg, "res/bg2.png");
	loadimage(&imgWin, "res/win.png");
	loadimage(&imgOver, "res/over.png");
	//初始化游戏数据
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			map[i][j] = 0;
		}
	}
	score = 0;
	lineCount = 0;
	level = 1;
	//初始化最高分
	ifstream file(RECORDER_FILE);
	if (!file.is_open())
	{
		cout << RECORDER_FILE << "打开失败" << endl;
		highestScore = 0;
	}
	else
	{
		file >> highestScore;
	}
	file.close();
	gameOver = false;
}

void Tetris::beginBg()
{
	initgraph(878, 1072);
	Index = 0;
	char name[128];
	for (int i = 0; i < 78; i++)
	{
		sprintf(name, "res/welcome/图层-%d.png", i + 1);
		loadimage(&beginImgBg[i], name);
	}
	while (1)
	{
		putimage(0, 0, &beginImgBg[Index]);
		Index = (Index + 1) % 78;
		Sleep(55);
		if (_kbhit())
		{
			if (_getch() == ' ')
			{
				break;
			}
			
		}
	}
}

void Tetris::play()
{
	init();
	nextBlock = new Block;
	curBlock = nextBlock;
	nextBlock = new Block;
	int timer = 0;
	while (1)
	{
		//接受用户输入
		keyEvent();
		timer += getDelay();
		if (timer > delay)
		{
			timer = 0;
			drop();
			//渲染画面
			update = true;
		}
		if (gameOver)
		{
			saveScore();
			//更新游戏结束界面
			displayOver();
			system("pause");
			init();//重新开始
		}
		if (update)
		{
			update = false;
			//更新游戏画面
			updateWindow();
			//更新游戏数据
			clearLine();
		}
	}
}

void Tetris::keyEvent()
{
	bool rotatFlag = false;
	unsigned char ch;
	int dx = 0;
	if (_kbhit())
	{
		ch = _getch();
		//如果按上方向键，先后返回：224 72
		//如果按下方向键，先后返回：224 80
		//如果按左方向键，先后返回：224 75
		//如果按右方向键，先后返回：224 77
		if (ch == 224)
		{
			ch = _getch();
			switch (ch)
			{
				case 72:
					rotatFlag = true;
					break;
				case 80:
					delay = SPEED_QUICK;
					break;
				case 75:
					dx = -1;
					break;
				case 77:
					dx = 1;
					break;
				default:
					break;
			}
		}
	}
	if (rotatFlag)
	{
		rotate();
		update = true;
	}
	if (dx != 0)
	{
		moveLeftRight(dx);
		update = true;
	}
}

void Tetris::updateWindow()
{
	putimage(0, 0, &imgBg);
	IMAGE** imgs = Block::getImages();
	BeginBatchDraw();
	for (int i = 0; i < rows; i++)
	{
		for (int j = 0; j < cols; j++)
		{
			if (map[i][j] == 0)
				continue;
			int x = j * blockSize + leftMargin;
			int y = i * blockSize + topMargin;
			putimage(x, y, imgs[map[i][j] - 1]);
		}
	}

	curBlock->draw(leftMargin, topMargin);
	nextBlock->draw(689, 150);
	drawScore();//绘制分数
	EndBatchDraw();
}

int Tetris::getDelay()
{
	static unsigned long long lastTime = 0;
	unsigned long long currentTime = GetTickCount();
	if (lastTime == 0)
	{
		lastTime = currentTime;
		return 0;
	}
	else
	{
		int ret = currentTime - lastTime;
		lastTime = currentTime;
		return ret;
	}
}

void Tetris::drop()
{
	bakBlock = *curBlock;
	curBlock->drop();

	if (!curBlock->blockInMap(map))
	{
		//把方块固化
		bakBlock.solidify(map);
		delete curBlock;
		curBlock = nextBlock;
		nextBlock = new Block;
		//检测游戏是否结束
		checkOver();
	}
	delay = SPEED_NORMAL[level - 1];
}

void Tetris::clearLine()
{
	int lines = 0;
	int k = rows - 1;
	for (int i = rows - 1; i >= 0; i--)
	{
		//检查第i行是否满行
		int count = 0;
		for (int j = 0; j < cols; j++)
		{
			if (map[i][j])
			{
				count++;
			}
			map[k][j] = map[i][j];//一边扫描一边存储
		}
		if (count < cols)
		{
			k--;//不是满行
		}
		else
		{
			lines++;//满行
		}
	}
	if (lines > 0)
	{
		int addScore[4] = { 10,30,60,80 };
		score += addScore[lines - 1];
		mciSendString("play res/xiaochu2.mp3", 0, 0, 0);
		update = true;

		level = (score + 99) / 100;
		if (level > MAX_LEVEL)
		{
			gameOver = true;
		}
		lineCount += lines;
	}
}

void Tetris::moveLeftRight(int offset)
{
	bakBlock = *curBlock;
	curBlock->moveLeftRight(offset);
	if (!curBlock->blockInMap(map))
	{
		*curBlock = bakBlock;
	}
}

void Tetris::rotate()
{
	if (curBlock->getBlockType() == 7)
	{
		return;
	}
	bakBlock = *curBlock;
	curBlock->rotate();
	if (!curBlock->blockInMap(map))
	{
		*curBlock = bakBlock;
	}
}

void Tetris::drawScore()
{
	char scoreText[32];
	sprintf_s(scoreText, sizeof(scoreText), "%d", score);
	LOGFONT f;
	gettextstyle(&f);//获取当前字体
	f.lfHeight = 60;
	f.lfWeight = 30;
	f.lfQuality = ANTIALIASED_QUALITY;//抗锯齿
	strcpy_s(f.lfFaceName, sizeof(f.lfFaceName), _T("Segoe UI Black"));
	settextstyle(&f);
	setbkmode(TRANSPARENT);//字体背景透明
	outtextxy(670, 727, scoreText);
	//绘制多少行
	sprintf_s(scoreText, sizeof(scoreText), "%d", lineCount);
	gettextstyle(&f);
	int xPos = 224 - f.lfWeight * strlen(scoreText);
	outtextxy(xPos, 817, scoreText);
	//绘制多少关
	sprintf_s(scoreText, sizeof(scoreText), "%d", level);
	outtextxy(194, 727, scoreText);
	//绘制最高分
	sprintf_s(scoreText, sizeof(scoreText), "%d", highestScore);
	outtextxy(670, 817, scoreText);
}

void Tetris::checkOver()
{
	gameOver = (curBlock->blockInMap(map) == false);
}

void Tetris::saveScore()
{
	if (score > highestScore)
	{
		highestScore = score;
		ofstream file(RECORDER_FILE);
		file << highestScore;
		file.close();
	}
}

void Tetris::displayOver()
{
	mciSendString("stop res/bg.mp3", 0, 0, 0);
	//游戏结束，胜利，失败
	if (level <= MAX_LEVEL)
	{
		putimage(262, 361, &imgOver);
		mciSendString("play res/over.mp3", 0, 0, 0);
	}
	else
	{
		putimage(262, 361, &imgWin);
		mciSendString("play res/win.mp3", 0, 0, 0);
	}
}
