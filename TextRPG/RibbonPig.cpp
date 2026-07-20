#include "RibbonPig.h"

unique_ptr<Monster> RibbonPig::Clone() const
{
	return make_unique<RibbonPig>(*this);
}

void RibbonPig::printAttackMessage()
{
	cout << "Ribbon Pig headbutts you!" << endl;
}