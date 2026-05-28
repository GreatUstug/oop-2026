#pragma once
#include "ICar.h"
#include "../Persons/IRacer.h"

class IRacingCar : public ICar<IRacer>
{
};
