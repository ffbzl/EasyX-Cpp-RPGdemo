#include "RandomerClass.h"

RandomerClass Randomer;

RandomerClass::RandomerClass(
	):gen(GetTickCount())
{		
}

int RandomerClass::getRandom()
{
    int ret = getRandom(1,10);
    return ret;
}

int RandomerClass::getRandom(int min, int max)
{
	std::uniform_int_distribution<int> dist(min, max);
    int ret = dist(gen);
    return ret;
}










