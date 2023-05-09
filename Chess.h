#pragma once
#include<easyx.h>
#include<vector>
#include<graphics.h>
using namespace std;
struct ChessPos
{
	int row;
	int col;
	ChessPos(int r = 0, int c = 0) :row(r), col(c) {}
};
typedef enum
{
	CHESS_WHITE = -1,//白棋
	CHESS_BLACK = 1//黑棋
}chess_kind_t;
class Chess
{
public:
	Chess(int gradeSize, int marginX, int marginY, float chessSize);
	void init();//初始化
	bool clickBoard(int x, int y, ChessPos* pos);//判断点击是否有效
	void chessDown(ChessPos* pos, chess_kind_t kind);//在pos处落kind
	int getGradeSize();//获取棋盘大小
	//判断指定位置是黑棋、白棋或空白
	int getChessData(ChessPos* pos);
	int getChessData(int row, int col);
	bool checkOver();//检查是否结束
private:
	IMAGE chessBlackImage;
	IMAGE chessWhiteImage;

	int gradeSize;//棋盘大小（13.15.17.19）
	int margin_x;//棋盘左边界
	int margin_y;//棋盘上边界
	float chessSize;//棋盘方格大小
	//chessMap[3][5]
	vector<vector<int>> chessMap;
	//谁落子
	bool playerFlag;//true黑走，flase白走,0空白，1黑子，-1白子
	void updateGameMap(ChessPos* pos);
	bool checkWin();//胜负已分true
	ChessPos lastPos;//最后落子位置
};

