#include "ChessGame.h"

ChessGame::ChessGame(Man* man, AI* ai, Chess* chess)
{
	this->man = man;
	this->ai = ai;
	this->chess = chess;

	man->init(chess);//初始化棋手
	ai->init(chess);
}

void ChessGame::play()
{
	chess->init();
	while (1)
	{
		//棋手先走
		man->go();
		if (chess->checkOver())
		{
			chess->init();
			continue;
		}
		//AI走
		ai->go();
		if (chess->checkOver())
		{
			chess->init();
			continue;
		}
	}

}
