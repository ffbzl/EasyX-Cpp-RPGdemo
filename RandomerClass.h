#ifndef RANDOMERCLASS_H
#define RANDOMERCLASS_H
#include <random>
#include <windows.h> 
class RandomerClass
{
	private:
		std::mt19937 gen;
	
	public:
		RandomerClass();
		int getRandom();
		int getRandom(int min, int max);
};

extern RandomerClass Randomer;
#endif
