#include <easyx.h>
#include <vector>
#ifndef ANIMATIONCLASS_H
#define ANIMATIONCLASS_H
#include "AudioManagerClass.h" 
class AnimationClass
{
	
	using u64= unsigned long long;
	
	private:
		u64 lastMove;
		int posNow = 0 ;
		std::vector< IMAGE* > pics;
		std::vector< IMAGE* > picsM;
		int gapTime;
	
			
	
	public:
		AnimationClass(int vectorLength, int gap);
		~AnimationClass() = default ;
		std::vector< IMAGE* >& getPics();
		std::vector< IMAGE* >& getPicsM();
		void activate();
	
		
		void draw(int x, int y);
		
	protected:
		void movePos();
		void shallWeMove();	
		
		
};

#endif
