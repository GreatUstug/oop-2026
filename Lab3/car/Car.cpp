#include "Car.h"
#include "gearRanges.h"
#include <stdexcept>
#include <string>

Car::Car()
	: m_isTurnedOn(false)
	, m_direction(Direction::Still)
	, m_gear(0)
	, m_speed(0)
{
}

bool Car::IsTurnedOn()
{
	return m_isTurnedOn;
}

std::string Car::GetDirection()
{
	switch (m_direction)
	{
	case Direction::Forward:
		return "Forward";
	case Direction::Still:
		return "Standing still";
	case Direction::Backward:
		return "Backward";
	default:
		return "Unexpected direction";
	}
}

int Car::GetSpeed()
{
	return m_speed;
}

int Car::GetGear()
{
	return m_gear;
}

void Car::TurnOnEngine()
{
	m_isTurnedOn = true;
}

void Car::TurnOffEngine()
{
	if (m_gear != 0 || m_speed != 0)
	{
		throw std::runtime_error("Engine must be in neutral gear and car stopped to be turned off");
	}
	m_isTurnedOn = false;
}

void Car::SetGear(int gear)
{
	if (gear < MIN_GEAR || gear > MAX_GEAR)
	{
		throw std::invalid_argument("Invalid gear");
	}
	if (!m_isTurnedOn && gear != 0)
	{
		throw std::runtime_error("Cannot set gear while engine is off");
	}
	if (!IsSpeedInGearRange(m_speed, gear))
	{
		throw std::runtime_error("Unsuitable current speed");
	}
	if (!IsAllowChangeDirToOpposite(m_direction, gear))
	{
		throw std::runtime_error("Cannot reverse while moving");
	}
	m_gear = gear;
}

void Car::SetSpeed(int speed)
{
	if (speed < 0)
	{
		throw std::invalid_argument("Speed cannot be negative");
	}
	if (!m_isTurnedOn)
	{
		throw std::runtime_error("Cannot set speed while engine is off");
	}
	if (m_gear == 0 && speed > m_speed)
	{
		throw std::runtime_error("Cannot accelerate on neutral");
	}
	if (!IsSpeedInGearRange(speed, m_gear))
	{
		throw std::runtime_error("Speed is out of gear range");
	}

	m_speed = speed;

	if (m_speed == 0)
	{
		m_direction = Direction::Still;
	}
	else
	{
		m_direction = (m_gear > 0) ? Direction::Forward : Direction::Backward;
	}
}

bool Car::IsSpeedInGearRange(int speed, int gear)
{
	try
	{
		const auto& rangeOfGear = GEAR_RANGES.at(gear);
		return speed >= rangeOfGear.min && speed <= rangeOfGear.max;
	}
	catch (const std::out_of_range&)
	{
		return false;
	}
}

bool Car::IsAllowChangeDirToOpposite(Direction direction, int gear)
{
	return (direction * gear) >= 0;
}