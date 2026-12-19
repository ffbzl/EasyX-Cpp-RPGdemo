#include "keysTrackClass.h"
#include "PlayerClass.h"

//keysTrackClass::keysTrackClass()
//{
//	keys.emplace({'w',0});
//	keys.emplace({'a',0});
//	keys.emplace({'s',0});
//	keys.emplace({'d',0});
//	keys.emplace({'z',0});
//	keys.emplace({'x',0});
//	keys.emplace({'c',0});
//	keys.emplace({27,0});// 27 stands for ESC 
//}

keysTrackClass::keysTrackClass(): 
		keys({
        {'w',0}, {'a',0}, {'s',0}, {'d',0},
        {'z',0}, {'x',0}, {'c',0}, {ESC,0},
        {VK_SHIFT,0},		
    	})
{
	
}

std::unordered_map<int,bool>& keysTrackClass::getKeys()
{
	return keys;
}

void keysTrackClass::down(int tar)
{
	keys[tar]=1;
}

void keysTrackClass::up(int tar)
{
	keys[tar]=0;
}

int keysTrackClass::getDirection()
{
	bool w = keys['w'];
	bool a = keys['a'];
	bool s = keys['s'];
	bool d = keys['d'];
	if(w&&s)
	{
		s=0;
	}
	if(a&&d)
	{
		d=0;
	}	
	
	int sum=w+a+s+d;
	
	if(sum==0){ return STOP; }
	
	
	if(sum==2)
{
	if(w&&a)
	{
		return L_U;
	}
	if(s&&a)
	{
		return L_D;
	}
	if(w&&d)
	{
		return R_U;
	}
	if(s&&d)
	{
		return R_D;
	}
}
	
	if(w){ return UP; }
	if(a){ return LEFT; }
	if(s){ return DOWN; }
	if(d){ return RIGHT; }
	
	return STOP;//nahhh, just in case.
}

void keysTrackClass::getMessage()
{
	ExMessage msg0;
	while(peekmessage(&msg0,EX_KEY))
	{
		if(msg0.message==WM_KEYDOWN)
		{
			switch(msg0.vkcode)
			{
			case 'W':
			case 'w':
			case VK_UP:	
				KeysChart.down('w');
				break;
				
			case 'A':
			case 'a':	
			case VK_LEFT:
				KeysChart.down('a');
				break;
				
			case 'S':
			case 's':
			case VK_DOWN:	
				KeysChart.down('s');
				break;
				
			case 'D':
			case 'd':
			case VK_RIGHT:	
				KeysChart.down('d');
				break;
				
			case 'Z':
			case 'z':	
				KeysChart.down('z');
				break;
				
			case 'X':
			case 'x':	
				KeysChart.down('x');
				break;
				
			case 'C':
			case 'c':	
				KeysChart.down('c');
				break;	
			
			case ESC:
				KeysChart.down(ESC);
				break;
			
			case VK_SHIFT:
				KeysChart.down(VK_SHIFT);	
				break;		
			}
		}
		
		if(msg0.message==WM_KEYUP)
		{
			switch(msg0.vkcode)
			{
			case 'W':
			case 'w':
			case VK_UP:	
				KeysChart.up('w');
				break;
				
			case 'A':
			case 'a':	
			case VK_LEFT:	
				KeysChart.up('a');
				break;
				
			case 'S':
			case 's':
			case VK_DOWN:	
				KeysChart.up('s');
				break;
				
			case 'D':
			case 'd':
			case VK_RIGHT:	
				KeysChart.up('d');
				break;
				
			case 'Z':
			case 'z':	
				KeysChart.up('z');
				boolZ=0;
				break;
				
			case 'X':
			case 'x':	
				KeysChart.up('x');
				boolX=0;
				break;
				
			case 'C':
			case 'c':	
				KeysChart.up('c');
				break;	
			
			case ESC:
				KeysChart.up(ESC);
				break;
				
			case VK_SHIFT:
				KeysChart.up(VK_SHIFT);
				break;			
			}
		}											
	}
	
}

int keysTrackClass::getMenuMessage(bool reset)
{


	
	if(reset)
	{
		boolW = 0;
		boolS = 0;
		boolA = 0;
		boolD = 0;
		boolZ = 0;
		boolX = 0;
	}
	
	ExMessage msg0;
	while(peekmessage(&msg0,EX_KEY))
	{
		if(msg0.message==WM_KEYDOWN)
		{
			switch(msg0.vkcode)
			{
			case 'W':
			case 'w':
			case VK_UP:	
				if(boolW)
				{
					continue;
				}else
				{
					boolW=1;
					return 'w';
				}
				break;
				
			case 'S':
			case 's':
			case VK_DOWN:	
				if(boolS)
				{
					continue;
				}else
				{
					boolS=1;
					return 's';
				}
				break;
			case 'A':
			case 'a':
			case VK_LEFT:	
				if(boolA)
				{
					continue;
				}else
				{
					boolA=1;
					return 'a';
				}
				break;
			case 'D':
			case 'd':
			case VK_RIGHT:	
				if(boolD)
				{
					continue;
				}else
				{
					boolD=1;
					return 'd';
				}
				break;	
				
				
			case 'Z':
			case 'z':	
				if(boolZ)
				{
					continue;
				}else
				{
					boolZ=1;
					return 'z';
				}
				break;
				
			case 'X':
			case 'x':	
				if(boolX)
				{
					continue;
				}else
				{
					boolX=1;
					return 'x';
				}
				break;

			}
		}
		
		if(msg0.message==WM_KEYUP)
		{
			switch(msg0.vkcode)
			{
			case 'W':
			case 'w':
			case VK_UP:	
				boolW=0;
				break;
				
			case 'S':
			case 's':
			case VK_DOWN:	
				boolS=0;
				break;
				
			case 'A':
			case 'a':
			case VK_LEFT:	
				boolA=0;
				break;	
				
			case 'D':
			case 'd':
			case VK_RIGHT:	
				boolD=0;
				break;	
				
				
			case 'Z':
			case 'z':	
				boolZ=0;
				break;
				
			case 'X':
			case 'x':	
				boolX=0;
				break;
		
			}
		}
		
													
	}

	return -1;
	
}

void keysTrackClass::lockZ()
{
	boolZ=1;
}

int keysTrackClass::getAct()
{
	int act=-1;
	
	if(getZ()){
		return 'z';
	}
	
	if(getX()){
		return 'x';
	}
	
	
	
	return act;
}

bool keysTrackClass::doWeRun()
{
	if(keys['c']||keys[VK_SHIFT])
	{
		return true;
	}
	
	return false;
}
bool keysTrackClass::getZ()
{
	if(keys['z']==0)
	{
		return false;
	}
	
	if(boolZ)
	{
		return false;
	}else
	{
		boolZ=1;
		return true;
	}
	
	
	
}

bool keysTrackClass::getX()
{
	if(keys['x']==0)
	{
		return false;
	}
	
	if(boolX)
	{
		return false;
	}else
	{
		boolX=1;
		return true;
	}
	
}

void keysTrackClass::reset()
{
	auto it = keys.begin();
	while(it!=keys.end())
	{
		(*it).second=0;
		++it;
	}
	getX();
	getZ();
}

void keysTrackClass::resetMove()
{
	keys['w']=0;
	keys['a']=0;
	keys['s']=0;
	keys['d']=0;
	keys[VK_SHIFT]=0;
}



