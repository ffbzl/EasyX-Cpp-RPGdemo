#include <functional>
#ifndef BOOKMENUCLASS_H
#define BOOKMENUCLASS_H

#include "ExtraMenuClass.h"
#include "AudioManagerClass.h" 

class BookMenuClass : public ExtraMenuClass
{
	protected:
		
	int wordsPerRow = 18;
	int rowsPerPage = 13;
	int rowNow=0;
	
	void changeWordsPerRow(int target);
	void changePage();
	void reset();
	
	public:
		BookMenuClass(float rx = 0.3, float ry = 0.15);
		std::function<void()> jamMessage() override;
		void draw() override;
		
		
};

void drawBook(float rSizeX, float rSizeY);
void testBook();

#endif
