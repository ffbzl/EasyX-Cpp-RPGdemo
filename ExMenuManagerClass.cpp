#include "ExMenuManagerClass.h"
#include "ItemManagerClass.h"
#include "EnemySet.h"
#include "Roamer.h"
#include <iostream>
	using std::cout;
	using std::endl;
ExMenuManagerClass ExMenuManager;

void ExMenuManagerClass::emplaceBook(std::string name, BookMenuClass input)
{
	BookMap[name]=input;
}

void ExMenuManagerClass::emplaceDia(std::string name, DiaMenuClass input)
{
	DiaMap[name]=input;
}

void ExMenuManagerClass::emplaceHint(std::string name, HintMenuClass input)
{
	HintMap[name]=input;
}

BookMenuClass* ExMenuManagerClass::getBook(std::string name)
{
	return &BookMap[name];
}

DiaMenuClass*  ExMenuManagerClass::getDia(std::string name)
{
	return &DiaMap[name];
}

HintMenuClass* ExMenuManagerClass::getHint(std::string name)
{
	return &HintMap[name];
}

void ExMenuManagerClass::ExMenuInit()
{
	cout<<"here"<<endl;
	emplaceBook("welcome", getWelcomeBook() );
	emplaceDia("testDia", getTestDia() );
	emplaceHint("testHint", getTestHint());
	emplaceHint("retreatHint", getRetreatHint());	
	emplaceDia("homeChat1",getHomeChat1());
	emplaceDia("homeChat1A",getHomeChat1A());
	emplaceDia("homeChat1B",getHomeChat1B());
	emplaceDia("death",getDeathDia());
	emplaceDia("theEnd",getEndDia());
	emplaceDia("guideChat",getGuideChat());
	emplaceDia("guideChat1A",getGuideChat1A());
	emplaceDia("guideChat1B",getGuideChat1B());
	emplaceDia("guideChat1C",getGuideChat1C());
	
}

void ExMenuManagerClass::removeExMenu()
{
	stater.addMenu(nullptr);
}

DiaMenuClass getHomeChat1()
{
	DiaMenuClass ret;
	
	ret.addText("早上好呢，");
	ret.addText("昨晚休息的好吗？");
	ret.changeAddPage();
	ret.addText("先从西边的草原开始吧？");
	ret.addText("猎些兔子来吧，又能热身又能改善伙食.");
	ret.changeAddPage();
	ret.addText("今天也不要靠近北边的营地哦。");
	ret.addText("那群家伙...");
	ret.addOption([](DiaMenuClass* tar){
		tar->options.push_back("我会离得远远的");
		tar->options.push_back("是时候做个了结了");
		tar->optionFuncs.push_back([]{		
			stater.addMenu(ExMenuManager.getDia("homeChat1A"));		
		});
		
		tar->optionFuncs.push_back([]{		
			static bool didIt=0;
			if(!didIt)
			{
				didIt=1;
				ItemManager.give(ItemManager.getItem("HealPotion"),1);
			}
			
			stater.addMenu(ExMenuManager.getDia("homeChat1B"));		
		});
		
	});
	
	return ret;
}

DiaMenuClass getHomeChat1A()
{
	DiaMenuClass ret;
	
	ret.addText("好哦~");
	ret.addText("一路顺风~");
	
	return ret;
}

DiaMenuClass getHomeChat1B()
{
	DiaMenuClass ret;
	
	ret.addText("如果这样的话...");
	ret.addText("愿风指引你。");
	
	return ret;
}

DiaMenuClass getGuideChat()
{
	DiaMenuClass ret;
	ret.smallText=true;
	
	ret.addText("我是本游戏的作者ffbzl捏,");
	ret.addText("由于引导做的确实不太好,我在这里补充了一些讲解.");
	ret.addText("（按Z继续）") ;
	ret.changeAddPage();
	ret.addText("按W/S或上下方向键选择选项");
	ret.addText("按Z确认选择");
	
	ret.addOption([](DiaMenuClass* tar){
		tar->options.push_back("关于技能与战斗的介绍");
		tar->options.push_back("打不过北边的挑战怎么办？");
		tar->options.push_back("如果你想听我的一些碎碎念");
		
		tar->optionFuncs.push_back([]
		{		
			stater.addMenu(ExMenuManager.getDia("guideChat1A"));		
		});
		
		tar->optionFuncs.push_back([]
		{				
			stater.addMenu(ExMenuManager.getDia("guideChat1B"));		
		});
		tar->optionFuncs.push_back([]
		{				
			stater.addMenu(ExMenuManager.getDia("guideChat1C"));		
		});
		
	});
	return ret;
}

DiaMenuClass getGuideChat1A()
{
	DiaMenuClass ret;
	
	ret.addText("斩击:造成30点伤害，朴实无华。");
	ret.addText("射击:造成60点伤害，但防御力减少一回合。");
	ret.addText("补刀还是好用的。");
	ret.addText("碎甲击:降低对方的防御，顺便打20血。");
	ret.changeAddPage();
	ret.addText("放血:施加每回合掉20血的debuff，顺便打10血。");
	ret.addText("防御：真的就是防御。");	
	
	return ret;
}

DiaMenuClass getGuideChat1B()
{
	DiaMenuClass ret;
	
	ret.addText("右下角有一个宝箱，药剂能增加100点HP上限。");	
	ret.addText("找老姐承认准备战斗爽的话，说不定会得到帮助呢。");
	ret.addText("还不行的话，多打点兔子试试，");
	ret.addText("兔子肉可以用来回血.");
	ret.changeAddPage();
	ret.addText("放血流真的挺强的.");
	
	return ret;
}

DiaMenuClass getGuideChat1C()
{
	DiaMenuClass ret;
	
	ret.addText("感谢你来听我的碎碎念,");
	ret.addText("只是一些开发过程中的琐事,");
	ret.addText("不想听的话连击Z跳过就好了.");	
	ret.changeAddPage();
	ret.addText("首先我认为,这是一部失败之作.");
	ret.addText("用图形库造轮子真的挺累的.");
	ret.addText("当你需要同时构思整体与局部时,");
	ret.addText("工作量真的是指数级增长.");
	ret.changeAddPage();
	ret.addText("许多模块的设计还是比较符合现代原则的,");
	ret.addText("但不断迭代的过程也耗费了大量时间,");
	ret.addText("真正开始设计玩法时,时间已经不够了.");
	ret.addText("所以让你玩到这么一个处处阉割的作品，");
	ret.addText("我很惭愧,也很抱歉.");
	ret.changeAddPage();
	ret.addText("不管怎样,虽然这是一个不够好的开始,");
	ret.addText("But no tomorrow without a yesterday.");
	ret.addText("祝你生活愉快.");
	return ret;
}

BookMenuClass getWelcomeBook()
{

	BookMenuClass retMenu;

	retMenu.addText("欢迎");
	retMenu.addText("以下为操作介绍");
	retMenu.addText("按'W'向上移动");
	retMenu.addText("按'A'向左移动");
	retMenu.addText("按'S'向下移动");
	retMenu.addText("按'D'向右移动");
	retMenu.addText("按住'shift'来奔跑");
	retMenu.addText("按'Z'向进行互动或确认，");
	retMenu.addText("也可以在对话中翻页");
	retMenu.addText("按'X'进行取消，闲置时按下会呼出菜单");
	retMenu.addText("按'C'也可以跑，有些人喜欢这样");
	retMenu.addText("\\ (^o^) /");
	retMenu.addText("按'X'关闭");

	return retMenu;
}

DiaMenuClass getTestDia()
{
	DiaMenuClass retMenu;
	retMenu.addText("这是测试对话，ellooo.");
	retMenu.changeAddPage();
	retMenu.addText("这是第二句话，ellooo.");
	return retMenu;
}

HintMenuClass getTestHint()
{
	HintMenuClass retMenu;
	retMenu.addText("你刚刚触发了");
	retMenu.addText("一个事件");
	return retMenu;
}

DiaMenuClass getLeaveDia()
{
	DiaMenuClass retMenu;
	
	retMenu.addText("确定要离开吗？");
	retMenu.addOption(leaveDiaFunc);
	
	return retMenu;
}

DiaMenuClass getRaidDia()
{
	DiaMenuClass retMenu;
	
	retMenu.addText("前有恶战,确认进入吗？");
	retMenu.addOption(raidDiaFunc);
	
	return retMenu;
}

DiaMenuClass getMarchDia()
{
	DiaMenuClass retMenu;
	
	retMenu.addText("将其夺回吧.");
	retMenu.addOption(marchDiaFunc);
	
	return retMenu;
}

DiaMenuClass getDeathDia()
{
	DiaMenuClass retMenu;
	
	retMenu.addText("你握着剑冲上前去的姿态确实很有英雄气概");
	retMenu.addText("——至少在你自己的想象中是如此。");	
	retMenu.changeAddPage();
	retMenu.addText("尖锐的异物避开了那些华而不实的招式，");
	retMenu.addText("随后刺入你肋骨间的缝隙。");
	retMenu.addText("你的动作突然变得很慢，很重，仿佛在深水中挥剑。");
	retMenu.changeAddPage();
	retMenu.addText("没有悲壮的挽歌，没有临终的幻象。");
	retMenu.addText("最后一次感受到鼻腔中湿润泥土的清香后，");
	retMenu.addText("...");
	retMenu.addText("");
	retMenu.addText("【BAD END：理想的骸骨】");
	retMenu.addOption(deathDiaFunc);
	
	return retMenu;
}

DiaMenuClass getEndDia()
{
	DiaMenuClass retMenu;
	
	retMenu.addText("随着最后一人的倒下");
	retMenu.addText("森林中终于不再弥漫异族的气味，");
	retMenu.addText("唯余腥甜与铁锈味在风中沉寂。");
	retMenu.changeAddPage();
	retMenu.addText("你如愿以偿，终于可以夺回一切。");
	retMenu.addText("但...");
	retMenu.addText("究竟有什么被改变了？");
	retMenu.changeAddPage();
	retMenu.addText("但无论如何，今夜，风会安静地穿过枝头");		
	retMenu.addText("而星光，将再一次只照亮风之民回家的路");		
	retMenu.addText("");
	retMenu.addText("【TRUE END：平庸之作，与我的全部】");
	retMenu.addOption(deathDiaFunc);
	
	return retMenu;
}

HintMenuClass getRetreatHint()
{
	HintMenuClass ret;
	
	ret.addText("逃走了");
	ret.addText("......");
	
	return ret;
}



void changeMap()
{
	ExMenuManager.removeExMenu();
	int former=Player.mapCode;
	int target=Player.mapNow->getTeleTarget();
	MapManager.changeMap(former,target);	
}

void leaveDiaFunc(DiaMenuClass* target)
{
	target->options.push_back("确定");
	target->options.push_back("取消");
	
	target->optionFuncs.push_back(changeMap);
	target->optionFuncs.push_back(removeExMenu);
}

void raidDiaFunc(DiaMenuClass* target)
{
	target->options.push_back("确定");
	target->options.push_back("取消");
	
	target->optionFuncs.push_back(toMarchDia);
	target->optionFuncs.push_back(removeExMenu);
}

void marchDiaFunc(DiaMenuClass* target)
{
	target->options.push_back("...");
	target->options.push_back("...");
	
	target->optionFuncs.push_back(finalBattle);
	target->optionFuncs.push_back(finalBattle);
}

void deathDiaFunc(DiaMenuClass* target)
{
	target->options.push_back("...");
	target->options.push_back("...");
	
	target->optionFuncs.push_back([]{exit(0);});
	target->optionFuncs.push_back([]{exit(0);});
}

void toRaidDia()
{
	static DiaMenuClass target = getRaidDia();
	stater.addMenu(&target);
}

void toMarchDia()
{
	static DiaMenuClass target = getMarchDia();
	stater.addMenu(&target);
}

void finalBattle()
{
	FightMenu.showUp(&finalFightControl);
	stater.change(FIGHTMENU);
	EnemySets.finalFight1();
}

void setLeaveDia()
{
	static DiaMenuClass target = getLeaveDia();
	stater.addMenu(&target);
}
void removeExMenu()
{
	stater.addMenu(nullptr);	
}

HintMenuClass getLoseHint()
{
	HintMenuClass ret;
	ret.addText("你被击倒了");
	ret.addText("......");
	
	return ret;
}












