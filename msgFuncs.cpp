#include <easyx.h>
#include <functional>
#include "msgFuncs.h"
#include "btnSub.h"
#include "ButtonClass.h"
#include "StateMach.h"
#include "keysTrackClass.h"
#include "PlayerClass.h"
#include "PauseMenuClass.h"


std::function<void()> enterMenuMessage()
{
	ExMessage msg0;
	while(peekmessage(&msg0,EX_MOUSE))
	{
		
		
		for(int i=0; i<enterMenuSum; i++)
		{		
			bool isIt = enterMenuBTN[i].isHover(msg0.x,msg0.y);	
			if(isIt)
			{
				switch(msg0.message)
				{
					case WM_LBUTTONUP:
						return enterMenuBTN[i].call();
						break;
				}
			}
					
		}
		
		
		
	}
	
	return []{};
}
std::function<void()> enterMenuSettMessage()
{
	ExMessage msg0;
	while(peekmessage(&msg0,EX_MOUSE))
	{
		
		
		for(int i=0; i<enterMenuSettSum; i++)
		{		
			bool isIt = enterMenuSettBTN[i].isHover(msg0.x,msg0.y);	
			if(isIt)
			{
				switch(msg0.message)
				{
					case WM_LBUTTONUP:
						return enterMenuSettBTN[i].call();
						break;
				}
			}
					
		}
		
		if(!(enterMenuSettBTN[0].isHoverUnavai(msg0.x,msg0.y))&&msg0.message==WM_LBUTTONUP)
		{
			return []
			{
				stater.change(ENTERMENU);
			};
		}
				
		
	}
	
	return []{};
}

std::function<void()> mainMenuMessage()
{
	KeysChart.getMessage();
	
	Player.move();
	
	
	if( KeysChart.getZ() )
	{  return Player.interact();  }
	
	if( KeysChart.getX() )
	{  PauseMenu.invasion();  }


	
	return []{};
}













