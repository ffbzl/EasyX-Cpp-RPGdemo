#include <easyx.h>
#include "ResClass.h"
#include "StateMach.h"
#include "PlayerClass.h"
#include "keysTrackClass.h"
#include "MapClass.h"
#include "MapManagerClass.h"
#include "PicManagerClass.h"
#include "DiaMenuClass.h"
#include "HintMenuClass.h"
#include "ExMenuManagerClass.h"
#include "FightMenuClass.h" 
#include "EnemySet.h"
#include "ItemManagerClass.h"
#include "PauseMenuClass.h"
#include "Roamer.h"
#include "AudioManagerClass.h"
#include "PauseMenuClass.h"
#include <iostream>

ResClass ResPara(1280,720);
PicManagerClass PicManager;
PlayerClass Player;
keysTrackClass KeysChart;
FightMenuClass FightMenu;
EnemySet EnemySets;
ItemManagerClass ItemManager;
PauseMenuClass PauseMenu;
AudioManager audioManager;


int main() {
	using std::cout;
	using std::endl;
	cout<<"-1"<<endl;
	//initgraph(ResPara.getWid(),ResPara.getHei(),EX_SHOWCONSOLE);	
	cout<<"0"<<endl;
	initgraph(ResPara.getWid(),ResPara.getHei());	
	devicesInitialization();
	cout<<"1"<<endl;
	ItemManager.Init();
	MapManager.mapInit();
	
	finalControlInit();
	cout<<"2"<<endl;
	
	LARGE_INTEGER frequency,lastTime,nowTime;
	
	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&lastTime);
	
	flushmessage();
	
	while(1){

		QueryPerformanceCounter(&lastTime);
		
		cleardevice();
		std::function<void()> func = stater.draw();
		func();	
		FlushBatchDraw();
		
		QueryPerformanceCounter(&nowTime);
		
		double gap = (double)(nowTime.QuadPart - lastTime.QuadPart) / frequency.QuadPart;
		gap*=1000;
		if(gap<0){ continue; }
		if(gap>16){ continue; }		
		Sleep(16.67-gap);

	}


	
	EndBatchDraw();
	getchar();
	
	return 0;
}

//备忘录: 完成最后的chat 
//2.    
//3. 
//
//
//
//
//

//二级备忘录:
//
//2. 音频播放 



