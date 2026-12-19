#ifndef CADET_H
#define CADET_H

#include "EnemyClass.h"

class Cadet : public EnemyClass
{
	public:
		std::vector< std::function<void()> > skills;
		
		void action() override ;
		void reset() override;
		
		
		Cadet();
};

#endif
