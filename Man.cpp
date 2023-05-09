#include "Man.h"
#include<Windows.h>
#pragma comment(lib,"winmm.lib")

void Man::init(Chess* chess)
{
	this->chess = chess;
}

void Man::go()
{
	ChessPos pos;
	//获取鼠标信息
	MOUSEMSG msg;
	while(1)
	{ 
		msg = GetMouseMsg();
		//通过chess对象调用落子是否有效以及落子功能
		if (msg.uMsg == WM_LBUTTONDOWN && chess->clickBoard(msg.x, msg.y, &pos))
			break;
		else if (msg.uMsg == WM_LBUTTONDOWN)
			mciSendString("play res/无效点击.mp3", 0, 0, 0);
	}
	//printf("%d,%d\n", pos.row, pos.col);
	chess->chessDown(&pos, CHESS_BLACK);
}
