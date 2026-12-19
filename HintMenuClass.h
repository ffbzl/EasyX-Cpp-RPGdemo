#ifndef HINTMENUCLASS_H
#define HINTMENUCLASS_H

#include <functional>
#include "ExtraMenuClass.h"

#define EXIST 0
#define CONDITIONAL 1

class HintMenuClass : public ExtraMenuClass
{
	using u64 = unsigned long long;
	
	protected:
		int rowNow=0;
		int wordsPerRow= 7;
		int rowsPerPage = 6;
		
		bool didWeShowed = false;
		
		bool hintType= EXIST;
		u64 startTime = 0;
		u64 existTime = 5;
		std::function<bool()> judgeFunc = []{return false;};
	
		bool shallWeClose();
		
	public:
		 
		HintMenuClass(bool type = EXIST, float rx=0, float ry=0, u64 existTimeT=5);
		void draw() override;
		std::function<void()> jamMessage() override;
		void addJudgeFunc(std::function<bool()> input);
		void reset();

};

void testHint();
#endif
