#include"../Game/PoolGame.h"

int main(int argc, char* argv[])
{
	srand((unsigned)time(0));
	PoolGame poolgame;
	if (!poolgame.Init("8 Ball Billiards", 1280, 720)) 
		return -1;

	poolgame.Run();
}