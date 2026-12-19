
#ifndef KEYSTRACKCLASS_H
#define KEYSTRACKCLASS_H

#include <unordered_map>
#include <easyx.h>

#define ESC 27
#define SHIFT 0x10 
#define MS_L 1000
#define MS_R 1001
#define MS_M 1002

class keysTrackClass
{
	private:
		std::unordered_map<int,bool> keys;//this was once designed as <char,bool>, but i wanted to track mouse too. 
		int retAct = 0;
		
		bool boolW = 0;
		bool boolS = 0;
		bool boolA = 0;
		bool boolD = 0;
		bool boolZ = 0;
		bool boolX = 0;
	
	public:
		keysTrackClass();
		
		std::unordered_map<int,bool>& getKeys(); 

		void down(int tar);
		void up(int tar);
		int getDirection();
		void getMessage();
		int getMenuMessage(bool reset=0); 
		void lockZ();
		
		
		int getAct();
		
		bool getZ();
		bool getX();
		
		bool doWeRun();
		
		void reset();
		void resetMove();
};

extern keysTrackClass KeysChart;

#endif
