#include "mapFuncs.h"

void showTestDia()
{	
	DiaMenuClass* target = ExMenuManager.getDia("testDia");
	stater.addMenu(target);	
}

void showTestHint()
{
	static bool showed = false;
	if(showed)
	{
		return;			
	}else
	{
		showed=true;
		HintMenuClass* target = ExMenuManager.getHint("testHint");
		stater.addMenu(target);
	}
	
}

