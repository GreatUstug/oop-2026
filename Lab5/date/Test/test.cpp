//#include <gtest/gtest.h>
//#include "../Date.h";
//
//TEST(DateTest, DaysInMonthForJanuary)
//{
//	Date date(1, Month::JANUARY, 2024); // просто чтобы скомпилировалось
//	SUCCEED();
//}
//
//TEST(DateTest, ConstructorDMYValid)
//{
//	EXPECT_NO_THROW(Date(15, Month::MARCH, 2020));
//}
//
//TEST(DateTest, ConstructorDMYInvalidDay)
//{
//	EXPECT_THROW(Date(32, Month::JANUARY, 1970), std::out_of_range);
//	EXPECT_THROW(Date(0, Month::JANUARY, 1970), std::out_of_range);
//}
//
//TEST(DateTest, ConstructorDMYInvalidMonth)
//{
//	EXPECT_THROW(Date(1, static_cast<Month>(13), 1970), std::out_of_range);
//}
//
//TEST(DateTest, ConstructorDMYInvalidYear)
//{
//	EXPECT_THROW(Date(1, Month::JANUARY, 1969), std::out_of_range);
//	EXPECT_THROW(Date(1, Month::JANUARY, 10000), std::out_of_range);
//}
//
//TEST(DateTest, ConstructorDMYFebruary29)
//{
//	EXPECT_THROW(Date(29, Month::FEBRUARY, 1971), std::out_of_range);
//	EXPECT_NO_THROW(Date(29, Month::FEBRUARY, 1972));
//}
//
//TEST(DateTest, DateToTimestampConversion)
//{
//	// 01.01.1970 = 0
//	Date date1(1, Month::JANUARY, 1970);
//	// Пока не можем проверить timestamp, проверим через дату
//	// Но сначала нужно реализовать DateToTimestamp
//
//	// 02.01.1970 = 1 день после эпохи
//	Date date2(2, Month::JANUARY, 1970);
//
//	// 01.02.1970 = 31 день после эпохи (31 день в январе)
//	Date date3(1, Month::FEBRUARY, 1970);
//
//	SUCCEED(); // Заглушка
//}
//
//TEST(DateTest, ConstructorFromTimestamp)
//{
//	EXPECT_NO_THROW(Date(0)); // 01.01.1970
//	EXPECT_NO_THROW(Date(31)); // 01.02.1970
//	EXPECT_NO_THROW(Date(365)); // 01.01.1971 (не високосный)
//}
//
//TEST(DateTest, ConstructorFromTimestampInvalid)
//{
//	// Слишком большое значение (после 9999 года)
//	// Пока не знаем точную максимальную дату, поставим большое число
//	EXPECT_THROW(Date(30000000000), std::out_of_range);
//}
//
//TEST(DateTest, GetDayMonthYear)
//{
//	Date date1(1, Month::JANUARY, 1970);
//	EXPECT_EQ(date1.GetDay(), 1u);
//	EXPECT_EQ(date1.GetMonth(), Month::JANUARY);
//	EXPECT_EQ(date1.GetYear(), 1970u);
//
//	Date date2(15, Month::MARCH, 2020);
//	EXPECT_EQ(date2.GetDay(), 15u);
//	EXPECT_EQ(date2.GetMonth(), Month::MARCH);
//	EXPECT_EQ(date2.GetYear(), 2020u);
//
//	Date date3(31, Month::DECEMBER, 9999);
//	EXPECT_EQ(date3.GetDay(), 31u);
//	EXPECT_EQ(date3.GetMonth(), Month::DECEMBER);
//	EXPECT_EQ(date3.GetYear(), 9999u);
//}
//
//TEST(DateTest, GetDayMonthYearFromTimestamp)
//{
//	Date date1(0);
//	EXPECT_EQ(date1.GetDay(), 1u);
//	EXPECT_EQ(date1.GetMonth(), Month::JANUARY);
//	EXPECT_EQ(date1.GetYear(), 1970u);
//
//	Date date2(31); // 01.02.1970
//	EXPECT_EQ(date2.GetDay(), 1u);
//	EXPECT_EQ(date2.GetMonth(), Month::FEBRUARY);
//	EXPECT_EQ(date2.GetYear(), 1970u);
//}
//
//TEST(DateTest, GetDayMonthYearConsistency)
//{
//	Date date1(15, Month::MARCH, 2020);
//	Date date2(date1.GetDay(), date1.GetMonth(), date1.GetYear());
//
//	EXPECT_EQ(date1.GetDay(), date2.GetDay());
//	EXPECT_EQ(date1.GetMonth(), date2.GetMonth());
//	EXPECT_EQ(date1.GetYear(), date2.GetYear());
//}
//
//TEST(DateTest, GetWeekDay)
//{
//	Date epoch(1, Month::JANUARY, 1970);
//	EXPECT_EQ(epoch.GetWeekDay(), WeekDay::THURSDAY);
//
//	Date day2(2, Month::JANUARY, 1970);
//	EXPECT_EQ(day2.GetWeekDay(), WeekDay::FRIDAY);
//
//	Date day7(7, Month::JANUARY, 1970);
//	EXPECT_EQ(day7.GetWeekDay(), WeekDay::WEDNESDAY);
//}
//
//TEST(DateTest, PrefixIncrement)
//{
//	Date date(31, Month::DECEMBER, 1970);
//	++date;
//	EXPECT_EQ(date.GetDay(), 1u);
//	EXPECT_EQ(date.GetMonth(), Month::JANUARY);
//	EXPECT_EQ(date.GetYear(), 1971u);
//}
//
//TEST(DateTest, PrefixIncrement)
//{
//	Date date(31, Month::DECEMBER, 1970);
//	++date;
//	EXPECT_EQ(date.GetDay(), 1u);
//	EXPECT_EQ(date.GetMonth(), Month::JANUARY);
//	EXPECT_EQ(date.GetYear(), 1971u);
//}
//
//TEST(DateTest, PostfixIncrement)
//{
//	Date date(31, Month::DECEMBER, 1970);
//	Date old = date++;
//
//	// old должен быть старым значением
//	EXPECT_EQ(old.GetDay(), 31u);
//	EXPECT_EQ(old.GetMonth(), Month::DECEMBER);
//	EXPECT_EQ(old.GetYear(), 1970u);
//
//	// date должен быть новым значением
//	EXPECT_EQ(date.GetDay(), 1u);
//	EXPECT_EQ(date.GetMonth(), Month::JANUARY);
//	EXPECT_EQ(date.GetYear(), 1971u);
//}
//
//TEST(DateTest, PrefixDecrement)
//{
//	Date date(1, Month::JANUARY, 1971);
//	--date;
//	EXPECT_EQ(date.GetDay(), 31u);
//	EXPECT_EQ(date.GetMonth(), Month::DECEMBER);
//	EXPECT_EQ(date.GetYear(), 1970u);
//}
//
////TEST(DateTest, PostfixDecrement)
////{
////	Date date(1, Month::JANUARY, 1971);
////	Date old = date--;
////
////	EXPECT_EQ(old.GetDay(), 1u);
////	EXPECT_EQ(old.GetMonth(), Month::JANUARY);
////	EXPECT_EQ(old.GetYear(), 1971u);
////
////	EXPECT_EQ(date.GetDay(), 31u);
////	EXPECT_EQ(date.GetMonth(), Month::DECEMBER);
////	EXPECT_EQ(date.GetYear(), 1970u);
////}
////
////TEST(DateTest, IncrementBoundaryMin)
////{
////	Date date(1, Month::JANUARY, 1970);
////	EXPECT_NO_THROW(--date); // Должен выбросить исключение
////	// TODO: проверка на исключение
////}
////
////TEST(DateTest, IncrementBoundaryMax)
////{
////	Date date(31, Month::DECEMBER, 9999);
////	EXPECT_THROW(++date, std::out_of_range);
////}
////
////TEST(DateTest, PlusEquals)
////{
////	Date date(28, Month::FEBRUARY, 2010);
////	date += 3;
////	EXPECT_EQ(date.GetDay(), 3u);
////	EXPECT_EQ(date.GetMonth(), Month::MARCH);
////	EXPECT_EQ(date.GetYear(), 2010u);
////
////	date += -2; // отрицательное значение
////	EXPECT_EQ(date.GetDay(), 1u);
////	EXPECT_EQ(date.GetMonth(), Month::MARCH);
////}
////
////TEST(DateTest, MinusEquals)
////{
////	Date date(1, Month::MARCH, 2010);
////	date -= 2;
////	EXPECT_EQ(date.GetDay(), 27u);
////	EXPECT_EQ(date.GetMonth(), Month::FEBRUARY);
////	EXPECT_EQ(date.GetYear(), 2010u);
////
////	date -= -3; // отрицательное значение
////	EXPECT_EQ(date.GetDay(), 2u);
////	EXPECT_EQ(date.GetMonth(), Month::MARCH);
////}
////
////TEST(DateTest, PlusEqualsBoundary)
////{
////	Date date(31, Month::DECEMBER, 9999);
////	EXPECT_THROW(date += 1, std::out_of_range);
////
////	Date date2(1, Month::JANUARY, 1970);
////	EXPECT_NO_THROW(date2 += 0);
////}