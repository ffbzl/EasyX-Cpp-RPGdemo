#ifndef NORMALRABBIT_Hc
#define NORMALRABBIT_H

#include "EnemyClass.h"
#include <functional>
#include <vector>

class NormalRabbit : public EnemyClass
{
	public:
		std::vector< std::function<void()> > skills;
		
		void action() override ;
		void reset() override;
		
		
		NormalRabbit();
	
};

#endif

