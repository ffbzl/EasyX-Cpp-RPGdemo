

#ifndef STATEMACH_H
#define STATEMACH_H

#include "MapClass.h"
#include "BookMenuClass.h"
#include "ExtraMenuClass.h"
#include "FightMenuClass.h"

#define ENTERMENU 1
#define ENTERMENU_SETTING 2
#define MAINMENU 3
#define PAUSE 4
#define FIGHTMENU 5
#define CLEARALL 6

class StateMach{
	private:
		int stateNow = ENTERMENU ;
		ExtraMenuClass* extraMenuNow = nullptr ;
		
		
		std::function<void()> drawWithExMenu();
		std::function<void()> drawPauseMenu();
		
	public:
		MapClass* mapNow;
		
		~StateMach() = default;
		std::function<void()> draw();
		
		void sleep();
		void change(int s);
		void addMenu(ExtraMenuClass* inputMenu);
		
};

extern StateMach stater;


#endif
