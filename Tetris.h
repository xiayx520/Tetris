#pragma once
#include<easyx.h>
#include<vector>
#include "Block.h"
using namespace std;
class Tetris
{
public:
	//构造函数
	Tetris(int rows, int cols, int left, int top, int blockSize);
	void init();//初始化
	void beginBg();
	void play();//开始游戏
private:
	void keyEvent();
	void updateWindow();
	int getDelay();//返回上一次调用函数间隔时间(ms)
	void drop();
	void clearLine();
	void moveLeftRight(int offset);
	void rotate();
	void drawScore();//绘制当前分数
	void checkOver();
	void saveScore();//保存最高分
	void displayOver();//绘制游戏结束画面

	int delay;
	bool update;//是否更新
	vector<vector<int>>map;
	int rows;
	int cols;
	int leftMargin;
	int topMargin;
	int blockSize;
	IMAGE imgBg;
	IMAGE imgOver;
	IMAGE imgWin;
	IMAGE beginImgBg[78];
	Block* curBlock;
	Block* nextBlock;//预告方块
	Block bakBlock;//备份上一个合法位置
	int score;
	int level;
	int lineCount;
	int highestScore;
	bool gameOver;//判断游戏是否结束
	int Index;
};

