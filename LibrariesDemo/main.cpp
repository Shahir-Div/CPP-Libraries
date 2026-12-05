// Quick tour of the four libraries (no keyboard input needed).
#include <iostream>
#include "../Libraries/clsString.h"
#include "../Libraries/clsDate.h"
#include "../Libraries/clsUtil.h"
#include "../Libraries/clsInputValidate.h"

using namespace std;

int main()
{
	cout << "===== clsString =====\n";
	clsString Name("mohammed shahir hawara");
	Name.UpperFirstLetterOfEachWord();
	cout << Name.Value << "  (" << Name.CountWords() << " words)\n";
	cout << "Reversed words : " << clsString::ReverseWordsInString("C++ is fun") << endl;
	cout << "Split & join   : " << clsString::JoinString(clsString::Split("a#//#b#//#c", "#//#"), " | ") << endl;

	cout << "\n===== clsDate =====\n";
	clsDate Today;
	cout << "Today          : " << Today.DateToString() << "  (" << Today.DayShortName() << ")\n";
	clsDate Leap(29, 2, 2024);
	Leap.IncreaseDateByOneYear();
	cout << "29/2/2024 + 1y : " << Leap.DateToString() << endl;
	cout << "Days in 2024   : " << clsDate::NumberOfDaysInAYear(2024) << endl;
	cout << "Days between 1/1/2024 and 1/3/2024 : "
		<< clsDate::GetDifferenceInDays(clsDate(1, 1, 2024), clsDate(1, 3, 2024)) << endl;
	clsDate::PrintMonthCalendar(2, 2024);

	cout << "\n===== clsUtil =====\n";
	clsUtil::Srand();
	cout << "Random key     : " << clsUtil::GenerateKey() << endl;
	string Secret = clsUtil::EncryptText("Hello World", 3);
	cout << "Encrypted      : " << Secret << "  ->  " << clsUtil::DecryptText(Secret, 3) << endl;
	cout << "1234567 in words: " << clsUtil::NumberToText(1234567) << endl;

	cout << "\n===== clsInputValidate =====\n";
	clsDate From(1, 1, 2024), To(31, 12, 2024);
	cout << "Is 15/6/2024 between 2024 start and end? "
		<< (clsInputValidate::IsDateBetween(clsDate(15, 6, 2024), From, To) ? "Yes" : "No") << endl;

	cout << "\nNow try the input functions:\n";
	int Age = clsInputValidate::ReadIntNumberBetween(1, 120, "Age must be between 1 and 120, enter again:\n");
	cout << "You entered age " << Age << endl;

	return 0;
}
