#include "../Car.h"
#include "../gearRanges.h"
#include <gtest/gtest.h>

int main(int argc, char** argv)
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}

// Car Init

TEST(CarInitializationTest, DefaultConstructorSetsCorrectInitialState)
{
	Car car;

	EXPECT_EQ(car.IsTurnedOn(), false);
	EXPECT_EQ(car.GetDirection(), "Standing still");
	EXPECT_EQ(car.GetGear(), 0);
	EXPECT_EQ(car.GetSpeed(), 0);
}

// Engine Control Tests

TEST(EngineControlTest, TurnOnEngineWhenOff)
{
	Car car;
	car.TurnOnEngine();

	EXPECT_EQ(car.IsTurnedOn(), true);
}

TEST(EngineControlTest, TurnOnEngineWhenAlreadyOn)
{
	Car car;
	car.TurnOnEngine();
	car.TurnOnEngine();

	EXPECT_EQ(car.IsTurnedOn(), true);
}

TEST(EngineControlTest, TurnOffEngineWithNonNeutralGearThrowsException)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(1);

	EXPECT_THROW(car.TurnOffEngine(), std::runtime_error);
}

TEST(EngineControlTest, TurnOffEngineWithNonZeroSpeedThrowsException)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(1);
	car.SetSpeed(15);
	car.SetGear(0);

	EXPECT_THROW(car.TurnOffEngine(), std::runtime_error);
}

TEST(EngineControlTest, TurnOffEngineWhenStoppedAndNeutral)
{
	Car car;
	car.TurnOnEngine();
	car.TurnOffEngine();

	EXPECT_EQ(car.IsTurnedOn(), false);
}

// Gear Setting Tests

TEST(GearSettingTest, SetGearBelowMinimumThrowsInvalidArgument)
{
	Car car;
	car.TurnOnEngine();

	EXPECT_THROW(car.SetGear(-2), std::invalid_argument);
}

TEST(GearSettingTest, SetGearAboveMaximumThrowsInvalidArgument)
{
	Car car;
	car.TurnOnEngine();

	EXPECT_THROW(car.SetGear(6), std::invalid_argument);
}

TEST(GearSettingTest, SetNonNeutralGearWhenEngineOffThrowsRuntimeError)
{
	Car car;

	EXPECT_THROW(car.SetGear(1), std::runtime_error);
}

TEST(GearSettingTest, SetNeutralGearWhenEngineOffSucceeds)
{
	Car car;

	car.SetGear(0);
	EXPECT_EQ(car.GetGear(), 0);
}

TEST(GearSettingTest, SetGearWithUnsuitableCurrentSpeedThrowsRuntimeError)
{
	Car car;
	car.TurnOnEngine();

	EXPECT_THROW(car.SetGear(2), std::runtime_error);
}

TEST(GearSettingTest, ChangeDirectionWhileMovingThrowsRuntimeError)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(1);
	car.SetSpeed(5);

	EXPECT_THROW(car.SetGear(-1), std::runtime_error);
}

TEST(GearSettingTest, SetValidGearSucceeds)
{
	Car car;
	car.TurnOnEngine();

	car.SetGear(1);
	EXPECT_EQ(car.GetGear(), 1);
}

// SpeedSet

TEST(SpeedSettingTest, SetNegativeSpeedThrowsInvalidArgument)
{
	Car car;
	car.TurnOnEngine();

	EXPECT_THROW(car.SetSpeed(-1), std::invalid_argument);
}

TEST(SpeedSettingTest, SetSpeedWhenEngineOffThrowsRuntimeError)
{
	Car car;

	EXPECT_THROW(car.SetSpeed(5), std::runtime_error);
}

TEST(SpeedSettingTest, SetSpeedOutsideGearRangeThrowsRuntimeError)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(1);

	EXPECT_THROW(car.SetSpeed(GEAR_RANGES.at(1).max + 1), std::runtime_error);
}

TEST(SpeedSettingTest, IncreaseSpeedOnNeutralGearThrowsRuntimeError)
{
	Car car;
	car.TurnOnEngine();

	EXPECT_THROW(car.SetSpeed(10), std::runtime_error);
}

TEST(SpeedSettingTest, DecreaseSpeedOnNeutralGearSucceeds)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(1);
	car.SetSpeed(15);
	car.SetGear(0);

	car.SetSpeed(10);
	EXPECT_EQ(car.GetSpeed(), 10);
}

// Dir

TEST(DirectionTest, ForwardDirectionWhenMovingForward)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(1);
	car.SetSpeed(20);

	EXPECT_EQ(car.GetDirection(), "Forward");
}

TEST(DirectionTest, BackwardDirectionWhenMovingReverse)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(-1);
	car.SetSpeed(10);

	EXPECT_EQ(car.GetDirection(), "Backward");
}

TEST(DirectionTest, StandingStillWhenSpeedZero)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(1);
	car.SetSpeed(20);
	car.SetSpeed(0);

	EXPECT_EQ(car.GetSpeed(), 0);
	EXPECT_EQ(car.GetDirection(), "Standing still");
}

// Gear

TEST(GearTransitionTest, ShiftFromFirstToSecondGearAtValidSpeed)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(1);
	car.SetSpeed(20);

	car.SetGear(2);
	car.SetSpeed(30);

	EXPECT_EQ(car.GetGear(), 2);
	EXPECT_EQ(car.GetSpeed(), 30);
}

TEST(GearTransitionTest, ShiftDownFromSecondToFirstGear)
{
	Car car;
	car.TurnOnEngine();
	car.SetGear(1);
	car.SetSpeed(30);
	car.SetGear(2);

	car.SetGear(1);
	car.SetSpeed(20);

	EXPECT_EQ(car.GetGear(), 1);
	EXPECT_EQ(car.GetSpeed(), 20);
}

TEST(ComplexScenarioTest, FullDriveCycle)
{
	Car car;

	car.TurnOnEngine();
	EXPECT_TRUE(car.IsTurnedOn());

	car.SetGear(1);
	car.SetSpeed(20);
	EXPECT_EQ(car.GetGear(), 1);
	EXPECT_EQ(car.GetSpeed(), 20);
	EXPECT_EQ(car.GetDirection(), "Forward");

	car.SetGear(2);
	car.SetSpeed(30);
	EXPECT_EQ(car.GetGear(), 2);
	EXPECT_EQ(car.GetSpeed(), 30);

	car.SetSpeed(20);
	car.SetGear(1);
	car.SetSpeed(10);

	car.SetSpeed(0);
	EXPECT_EQ(car.GetDirection(), "Standing still");

	car.SetGear(-1);
	car.SetSpeed(10);
	EXPECT_EQ(car.GetGear(), -1);
	EXPECT_EQ(car.GetSpeed(), 10);
	EXPECT_EQ(car.GetDirection(), "Backward");

	car.SetSpeed(0);
	car.SetGear(0);
	car.TurnOffEngine();
	EXPECT_FALSE(car.IsTurnedOn());
}