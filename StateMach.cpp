#include <functional>
#include <easyx.h> 
#include "StateMach.h"
#include "drawFuncs.h"
#include "msgFuncs.h"
#include "BookMenuClass.h"
#include "ExtraMenuClass.h"
#include "ExMenuManagerClass.h"
#include "PauseMenuClass.h"

StateMach stater;

#include <iostream>
using std::cout;
using std::endl;

	
std::function<void()> StateMach::draw()
{
	if(stateNow==PAUSE)
	{
		return drawPauseMenu();
	}
	if(extraMenuNow!=nullptr)
	{
		return drawWithExMenu();		
	}
	
	std::function<void()> func;
	switch(stateNow)
	{
		case ENTERMENU:
			func = enterMenuMessage();
			drawEnterMenu();
			return func;
			
		case ENTERMENU_SETTING:
			func = enterMenuSettMessage();
			drawEnterMenu();
			drawEnterMenu_Setting();
			return func;
		case MAINMENU:
			func = mainMenuMessage();
			drawMainMenu();
			return func;
		case FIGHTMENU:
			if(stateNow!=FIGHTMENU)
			{ return []{}; }
			
			func = FightMenu.getMessage();
			FightMenu.draw(); 
			return func;	
		case CLEARALL:	
			return []{};	
	}
	
	return []{};
}

std::function<void()> StateMach::drawWithExMenu()
{

	std::function<void()> func;
	switch(stateNow)
	{
		case ENTERMENU:
			drawEnterMenu();
			extraMenuNow->draw();
			return extraMenuNow->jamMessage();
			
		case ENTERMENU_SETTING:
			drawEnterMenu();
			drawEnterMenu_Setting();
			extraMenuNow->draw();	
			return extraMenuNow->jamMessage();
			
		case MAINMENU:

			drawMainMenu();
			if(extraMenuNow==nullptr)
			{ return []{}; }

			extraMenuNow->draw();

			return extraMenuNow->jamMessage();
		case CLEARALL:	
			if(extraMenuNow==nullptr)
			{ return []{}; }

			extraMenuNow->draw();

			return extraMenuNow->jamMessage();
			
	}
	return []{};
}

std::function<void()> StateMach::drawPauseMenu()
{
	drawMainMenu();
	PauseMenu.draw();
	return PauseMenu.getMessage();
}

void StateMach::sleep()
{
	switch(stateNow)
	{
		case ENTERMENU:
		case ENTERMENU_SETTING:
			Sleep(1);
			break;
	}
}

void StateMach::change(int s)
{
	stateNow=s;
	extraMenuNow = nullptr;
	FlushBatchDraw();
}

void StateMach::addMenu(ExtraMenuClass* inputMenu)
{
	extraMenuNow = inputMenu;
}








