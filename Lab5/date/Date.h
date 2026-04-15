// Месяц
enum class Month
{
    JANUARY = 1, FEBRUARY, MARCH, APRIL,
    MAY, JUNE, JULY, AUGUST, SEPTEMBER,
    OCTOBER, NOVEMBER, DECEMBER
};

// День недели
enum class WeekDay
{
    SUNDAY = 0, MONDAY, TUESDAY, WEDNESDAY,
    THURSDAY, FRIDAY, SATURDAY
};

// Дата в формате день-месяц-год. Год в диапазоне от 1970 до 9999
class Date
{
public:
    // инициализируем дату заданными днем, месяцем и годом.
    // примечание: год >= 1970
    Date(unsigned day, Month month, unsigned year);

    //// инициализируем дату количеством дней, прошедших после 1 января 1970 года
    //// например, 2 = 3 января 1970, 32 = 2 февраля 1970 года и т.д.
    explicit Date(unsigned timestamp);

    //// Конструктор по умолчанию. Создаёт дату, равную 1 января 1970.
    Date();

	static unsigned DaysInMonth(Month month, unsigned year);
    
    //// возвращает день месяца (от 1 до 31)
    unsigned GetDay()const;

    //// возвращает месяц
    Month GetMonth()const;

    //// возвращает год
    unsigned GetYear()const;

    //// возвращает день недели
    WeekDay GetWeekDay()const;
	Date& operator++();

    //// возвращает информацию о корректности хранимой даты.
    //// Например, после вызова CDate date(99, static_cast<Month>(99), 10983);
    //// или после:
    //// CDate date(1, January, 1970); --date;
    //// метод date.IsValid() должен вернуть false;
    //bool IsValid()const; // См. примечание
private:
	struct DateDMY
	{
		unsigned day;
		Month month;
		unsigned year;
	};
	static unsigned DateToTimestamp(unsigned day, Month month, unsigned year);
	static Date::DateDMY TimestampToDate(unsigned timestamp);  
    static bool IsLeapYear(unsigned year);
	DateDMY m_dateDMY;
    unsigned m_timestamp;
};