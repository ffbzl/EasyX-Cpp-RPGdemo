#ifndef PAUSEMENUCLASS_H
#define PAUSEMENUCLASS_H

#include <easyx.h>
#include <functional>
#include "drawFuncs.h"
#include "KeysTrackClass.h"
#include "StateMach.h"
#include "SlotClass.h"

#define RESUME 0
#define ITEM 1
#define LOAD 2
#define SAVE 3 
#define LEAVE 4
#define CANCEL 111

  

class PauseMenuClass
{
	private:
		std::vector<SlotClass> slots;
		int slotPos=0;
		void slotsInit();
		void moveSlot(int direction);
		
		int activeOp=CANCEL;
		int posNow=0;
		int posNowMax=4;
		
		void toCancel();
		void resume();
		void item();
		void load();
		void save();
		void leave();
		
		void doIt();
		void movePosNow(int act);
		
		void drawItems();
		void processMessage(int act);
		void clearSlots();
	public:
		PauseMenuClass();
		void init();
		void invasion();
		void draw();
		std::function<void()> getMessage();
		
		void refresh(); 
	
		
};

extern PauseMenuClass PauseMenu;

#endif
