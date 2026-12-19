#ifndef TESTENEMY_H
#define TESTENEMY_H

#include "EnemyClass.h"
#include "PicManagerClass.h"

class TestEnemy : public EnemyClass
{
	public:
		
		TestEnemy();
		void action() override;
		void reset() override;
};

#endif
