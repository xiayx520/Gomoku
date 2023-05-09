#include "AI.h"

void AI::init(Chess* chess)
{
	this->chess = chess;
	int size = chess->getGradeSize();
	for (int i = 0; i < size; i++)
	{
		vector<int> row;
		for (int j = 0; j < size; j++)
		{
			row.push_back(0);
		}
		scoreMap.push_back(row);
	}
}

void AI::go()
{
	ChessPos pos = think();
	Sleep(1000);
	chess->chessDown(&pos, CHESS_WHITE);
}

void AI::calculateScore()
{
	int personNUM = 0;//棋手有多少个连续的棋子
	int aiNUM = 0;//AI有多少连续的棋子
	int emptyNUM = 0;//该方向有多少个空白位
	//评分向量组清零
	for (int i = 0; i < scoreMap.size(); i++)
	{
		for (int j = 0; j < scoreMap[i].size(); j++)
		{
			scoreMap[i][j] = 0;
		}
	}
	int size = chess->getGradeSize();
	for (int row = 0; row < size; row++)
	{
		for (int col = 0; col < size; col++)
		{
			//对每个点进行计算
			if (chess->getChessData(row, col))
				continue;
			// 遍历周围八个方向
			for (int y = -1; y <= 0; y++)
			{
				for (int x = -1; x <= 1; x++)
				{
					// 重置
					
					if (y == 0 && x == 0)
						continue;
					if (y == 0 && x != 1)
						continue;
					personNUM = 0;
					aiNUM = 0;
					emptyNUM = 0;
					//判断黑子落子情形（正反两个方向）
					for (int i = 1; i <= 4; i++)
					{
						int curRow = row + i * y;
						int curCol = col + i * x;
						if (curRow >= 0 && curRow < size &&
							curCol >= 0 && curCol < size &&
							chess->getChessData(curRow, curCol) == 1)
						{
							personNUM++;
						}
						else if (curRow >= 0 && curRow < size &&
							curCol >= 0 && curCol < size &&
							chess->getChessData(curRow, curCol) == 0)
						{
							emptyNUM++;
							break;
						}
						else
							break;
					}
					for (int i = 1; i <= 4; i++)
					{
						int curRow = row - i * y;
						int curCol = col - i * x;
						if (curRow >= 0 && curRow < size &&
							curCol >= 0 && curCol < size &&
							chess->getChessData(curRow, curCol) == 1) // 真人玩家的子
						{
							personNUM++;
						}
						else if (curRow >= 0 && curRow < size &&
							curCol >= 0 && curCol < size &&
							chess->getChessData(curRow, curCol) == 0) // 空白位
						{
							emptyNUM++;
							break;
						}
						else            // 出边界
							break;
					}
					if (personNUM == 1)
						scoreMap[row][col] += 10;
					else if (personNUM == 2)
					{
						if (emptyNUM == 1)
							scoreMap[row][col] += 30;
						else if (emptyNUM == 2)
							scoreMap[row][col] += 40;
					}
					else if (personNUM == 3)
					{
						if (emptyNUM == 1)
							scoreMap[row][col] = 60;
						else if (emptyNUM == 2)
							scoreMap[row][col] = 5000;
					}
					else if (personNUM == 4)
						scoreMap[row][col] = 20000;
					//判断白棋落子情形（正反两个方向）
					emptyNUM = 0;
					for (int i = 1; i <= 4; i++)
					{
						int curRow = row + i * y;
						int curCol = col + i * x;
						if (curRow >= 0 && curRow < size &&
							curCol >= 0 && curCol < size &&
							chess->getChessData(curRow, curCol) == -1)
						{
							aiNUM++;
						}
						else if (curRow >= 0 && curRow < size &&
							curCol >= 0 && curCol < size &&
							chess->getChessData(curRow, curCol) == 0)
						{
							emptyNUM++;
							break;
						}
						else
							break;
					}
					for (int i = 1; i <= 4; i++)
					{
						int curRow = row - i * y;
						int curCol = col - i * x;
						if (curRow >= 0 && curRow < size &&
							curCol >= 0 && curCol < size &&
							chess->getChessData(curRow, curCol) == -1) // 真人玩家的子
						{
							aiNUM++;
						}
						else if (curRow >= 0 && curRow < size &&
							curCol >= 0 && curCol < size &&
							chess->getChessData(curRow, curCol) == 0) // 空白位
						{
							emptyNUM++;
							break;
						}
						else            // 出边界
							break;
					}
					if (aiNUM == 0)
						scoreMap[row][col] += 5;
					else if (aiNUM == 1)
						scoreMap[row][col] += 10;
					else if (aiNUM == 2)
					{
						if (emptyNUM == 1)
							scoreMap[row][col] += 25;
						else if (emptyNUM == 2)
							scoreMap[row][col] += 50;
					}
					else if (aiNUM == 3)
					{
						if (emptyNUM == 1)
							scoreMap[row][col] += 55;
						else if (emptyNUM == 2)
							scoreMap[row][col] += 10000;
					}
					else if (aiNUM >= 4)
						scoreMap[row][col] += 30000;
				}
			}
		}
	}
}

ChessPos AI::think()
{
	calculateScore();
	vector<ChessPos> maxPoints;
	int maxScore = 0;
	int size = chess->getGradeSize();
	for (int row = 0; row < size; row++)
	{
		for (int col = 0; col < size; col++)
		{
			if (chess->getChessData(row, col) == 0)
			{
				if (scoreMap[row][col] > maxScore)
				{
					maxScore = scoreMap[row][col];
					maxPoints.clear();
					maxPoints.push_back(ChessPos(row, col));
				}
				else if (scoreMap[row][col] == maxScore)
				{
					maxPoints.push_back(ChessPos(row, col));
				}
			}
		}
	}
	int index = rand() % maxPoints.size();
	return maxPoints[index];
}
