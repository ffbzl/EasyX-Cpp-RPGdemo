#include <easyx.h>
#include <vector>
#include "AnimationClass.h"
#include "drawFuncs.h"

AnimationClass::AnimationClass(
	int vectorLength,
 	int gap
	 ):
	 pics(vectorLength),
	 picsM(vectorLength),
	 gapTime(gap)
{
	
}

std::vector< IMAGE* >& AnimationClass::getPics()
{
	return pics;
}

std::vector< IMAGE* >& AnimationClass::getPicsM()
{
	return picsM;
}

void AnimationClass::activate()
{
	lastMove = GetTickCount();
	posNow=0;		
}
void AnimationClass::shallWeMove()
{
	u64 timeNow = GetTickCount();
	if(timeNow - lastMove >= gapTime)
	{
		lastMove=timeNow;
		movePos();
		static int act=0;
		if(act==0)
		{
			audioManager.play("sounds/step1.wav");
			act=1;
		}else
		{
			audioManager.play("sounds/step2.wav");
			act=0;
		}
		
	}else
	{
	
	}
	
	
}
	
void AnimationClass::movePos()
{
	if(posNow==pics.size()-1)
	{
		posNow=0;
	}else
	{
		++posNow;
	}
		
}
	
void AnimationClass::draw(int x, int y)
{
	shallWeMove();	
	drawTransIMG(x, y, pics[posNow], picsM[posNow]);	
}
	
	
	
	
	
	
	
	
	
	
