#pragma once
#include "ICar.h"
#include "../Persons/IPerson.h"

class ITaxi : public ICar<IPerson>
{
};
