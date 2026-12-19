
#ifndef DIAMENUCLASS_H
#define DIAMENUCLASS_H
#include "ExtraMenuClass.h"
#include <set>
#include <map>
#include "AudioManagerClass.h" 


class DiaMenuClass : public ExtraMenuClass
{
	protected:
	int wordsPerRow = 29;
	int rowsPerPage = 5;
	int rowNow = 0;
	
	std::set<int> ifHave;
	std::map< int, std::function<void(DiaMenuClass*)> > preOptionFuncs;
	bool ifOption = false;
	
	int optionNow=0;
	

	void moveOpNow(int act);
	void optionClear();
	void reset();
	void changePage();
		
	
	 public:
	 	
	 	bool isActive=false;
	 	bool smallText=false;
	 	
	 	std::vector<LPCTSTR> options;
		std::vector< std::function<void()> > optionFuncs;
	 	
		DiaMenuClass(float rx = 0.15, float ry = 0.65);
		void draw() override ;
		std::function<void()> jamMessage() override;
		std::function<void()> jamMessageOp();
		
		
		void addOption(std::function<void(DiaMenuClass*)> inputFunc);
		
};



void testDia();
void drawDiaMenu(int x, int y,float rSizeX, float rSizeY);

#endif
