#ifndef GUARD_H
#define GUARD_H

#include "EnemyClass.h"

class Guard : public EnemyClass
{
	public:
		std::vector< std::function<void()> > skills;
		
		void action() override ;
		void reset() override;
		
		
		Guard();
};

#endif
