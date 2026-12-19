#ifndef SLOTCLASS_H
#define SLOTCLASS_H

#include <easyx.h>
#include "SkillClass.h"

class SlotClass
{
	private:
		//float Rleft,Rtop,Rright,Rbottom;
	
	public:
		int left;
		int top;
		int right;
		int bottom;
		LPCTSTR text;
		COLORREF color;	
		bool isActive = false;	
		int num=0;
		
		
	
	
		SkillClass target;
		
		void load(SkillClass* input);
		void load(SkillClass* input,int quantity);
		
		SlotClass()=default;
		SlotClass(int Left, int Top, int Right, int Bottom, LPCTSTR Text="≤‚ ‘", COLORREF Color=WHITE);
		void resize(int Left, int Top, int Right, int Bottom);
		void changeText(LPCTSTR Text);
		void draw();
		void drawNum();
		void clear();
		
		void refresh();
		
};

#endif
