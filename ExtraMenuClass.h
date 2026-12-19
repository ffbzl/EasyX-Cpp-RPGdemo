

#ifndef EXTRAMENUCLASS_H
#define EXTRAMENUCLASS_H

#include <easyx.h>
#include <vector>
#include <functional>

class ExtraMenuClass
{
	protected:
		int x,y;
		std::vector< std::vector<LPCTSTR> > text;
		int pageNow=0;
		
		float rX,rY;
		
	
	
	public:
		
		ExtraMenuClass(float rx, float ry);
		void refresh();
		virtual void draw() = 0;
		virtual std::function<void()> jamMessage() = 0;
		void addText(LPCTSTR inputStr);
		void changeAddPage();
		
	
		
};

#endif
