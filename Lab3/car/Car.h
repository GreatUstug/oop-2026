#pragma once
#include <string>

class Car
{
public:
	Car();
	bool IsTurnedOn();
	std::string GetDirection();
	int GetGear();
	int GetSpeed();
	void TurnOnEngine();
	void TurnOffEngine();
	void SetGear(int gear);
	void SetSpeed(int speed);

private:
	enum Direction
	{
		Backward = -1,
		Still = 0,
		Forward = 1
	};

	bool IsSpeedInGearRange(int speed, int gear);
	bool IsAllowChangeDirToOpposite(Direction direction, int gear);

	bool m_isTurnedOn;
	Direction m_direction;
	int m_speed;
	int m_gear;
};