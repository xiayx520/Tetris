//Block方块类，Tertis游戏类
#include "Tetris.h"

int main()
{
	Tetris game(20, 10, 263, 133, 36);
	game.beginBg();
	game.play();
	return 0;
}