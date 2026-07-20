#include "OrangeMushroom.h"

unique_ptr<Monster> OrangeMushroom::Clone() const
{
	return make_unique<OrangeMushroom>(*this);
}

void OrangeMushroom::printAttackMessage()
{
	cout << "Releases poisonous spores!" << endl;
}