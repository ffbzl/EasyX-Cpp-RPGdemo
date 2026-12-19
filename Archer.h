#ifndef ARCHER_H
#define ARCHER_H

#include "EnemyClass.h"

class Archer : public EnemyClass
{
	public:
		std::vector< std::function<void()> > skills;
		
		void action() override ;
		void reset() override;
		
		
		Archer();
};

#endif
