#include <easyx.h>
#include "ButtonClass.h"
#include "drawFuncs.h"
#include "AIStuff.h"
#include "btnSub.h"
COLORREF availableButton = RGB(245, 240, 230);
COLORREF unavailableButton = RGB(190, 190, 195);
COLORREF selected = RGB(120, 170, 220);
COLORREF tempColor =  RGB(230, 240, 235);

ButtonClass enterMenuBTN[enterMenuSum]=
{
	ButtonClass(0.1, 0.35, 0.2, 0.45, "开始",availableButton, toMainMenu, 1, SOLID_BTN),
	ButtonClass(0.1, 0.50, 0.2, 0.60, "继续",unavailableButton, NA, 0, SOLID_BTN),
	ButtonClass(0.1, 0.65, 0.2, 0.75, "设置",availableButton, settings, 1, SOLID_BTN),
	ButtonClass(0.1, 0.80, 0.2, 0.90, "退出",availableButton, termination, 1, SOLID_BTN),
	ButtonClass(0.6, 0.85, 0.9, 0.95, "Author:FFBZL from HTU.",BLACK, gotoMyHomepage, 1, TEXT_BTN),
	ButtonClass(0.3, 0.05, 0.7, 0.25, "RPGdemo",BLACK, NA, 0, TEXT_BTN),
	ButtonClass(0.6, 0.75, 0.9, 0.85, "Art support：高高",BLACK, toArtHomepage, 1, TEXT_BTN),
};

ButtonClass enterMenuSettBTN[enterMenuSettSum]=
{
	ButtonClass(0.30, 0.25, 0.70, 0.75, " ",tempColor, NA, 0, SOLID_BTN),
	//gap=0.03 hei=0.09
	ButtonClass(0.40, 0.33, 0.60, 0.42, "1920X1080",tempColor, resChange1080P, 1, SOLID_BTN),
	ButtonClass(0.40, 0.45, 0.60, 0.54, "1280X720",tempColor, resChange720P, 1, SOLID_BTN),
	ButtonClass(0.40, 0.57, 0.60, 0.66, "640X360",tempColor, resChange360P, 1, SOLID_BTN),
};

//void drawEnterMenu(){
//	COLORREF availableButton = RGB(245, 240, 230);
//	COLORREF unavailableButton = RGB(190, 190, 195);
//	
//	makeButton(0.1,0.35,0.2,0.45,availableButton,"开始");
//	makeButton(0.1,0.50,0.2,0.60,unavailableButton,"继续");
//	makeButton(0.1,0.65,0.2,0.75,availableButton,"设置");
//	makeButton(0.1,0.80,0.2,0.90,availableButton,"退出");
//	
//	plainTextButton(0.6,0.85,0.9,0.95,"Author:FFBZL from HTU.");
//	
//	plainTextButton(0.3,0.05,0.7,0.25,"Title here!");	
//	
//	
//}









