// Quick self-checks for the libraries (no framework needed).
// Build:  g++ -std=c++17 -fms-extensions -fdeclspec Tests/Tests.cpp -o tests   (or clang++)
// In Visual Studio just add this file to a console project and run.

#include <iostream>
#include <string>
#include <sstream>
#include "../Libraries/clsString.h"
#include "../Libraries/clsDate.h"
#include "../Libraries/clsUtil.h"
#include "../Libraries/clsInputValidate.h"

using namespace std;

static int Passed = 0, Failed = 0;

template <class T, class U>
static void Check(const string& Name, const T& Actual, const U& Expected)
{
	if (Actual == Expected)
		Passed++;
	else
	{
		Failed++;
		cout << "FAILED: " << Name << "\n   actual   : " << Actual << "\n   expected : " << Expected << endl;
	}
}

int main()
{
	// ---------------- clsString ----------------
	Check("CountWords", clsString::CountWords("  Hello   World  Again "), 3);
	Check("UpperFirstLetterOfEachWord", clsString::UpperFirstLetterOfEachWord("ali bin abi talib"), string("Ali Bin Abi Talib"));
	Check("LowerFirstLetterOfEachWord", clsString::LowerFirstLetterOfEachWord("ALI BIN"), string("aLI bIN"));
	Check("InvertAllLettersCase", clsString::InvertAllLettersCase("aBc"), string("AbC"));
	Check("CountVowels", clsString::CountVowels("Programming"), 3);
	Check("CountSpecificLetter (ignore case)", clsString::CountSpecificLetter("Mississippi", 'S', false), 4);
	Check("Split", (int)clsString::Split("a#//#b#//#c", "#//#").size(), 3);
	Check("JoinString", clsString::JoinString(clsString::Split("a b c", " "), "-"), string("a-b-c"));
	Check("JoinString (empty)", clsString::JoinString(vector<string>(), "-"), string(""));
	Check("Trim", clsString::Trim("   hi there  "), string("hi there"));
	Check("ReverseWordsInString", clsString::ReverseWordsInString("one two three"), string("three two one"));
	Check("ReplaceWord", clsString::ReplaceWord("I love C++ and c++", "c++", "Java", false), string("I love Java and Java"));
	Check("RemovePunctuations", clsString::RemovePunctuations("a,b.c!"), string("abc"));
	{
		clsString S("hello big world");
		Check("object ReplaceWord (MatchCase=false)", S.ReplaceWord("BIG", "small", false), string("hello small world"));
		S.UpperAllString();
		Check("object UpperAllString", S.Value, string("HELLO BIG WORLD"));
	}
	// Arabic text (UTF-8 bytes are negative chars) must not crash
	// the UTF-8 bytes of two Arabic letters (written as escapes so the file does not depend on the compiler code page)
	Check("Arabic text does not crash", clsString::UpperAllString("\xD9\x85\xD8\xB1").length(), (size_t)4);

	// ---------------- clsDate ----------------
	Check("NumberOfDaysInAYear 2023", clsDate::NumberOfDaysInAYear(2023), 365);
	Check("NumberOfDaysInAYear 2024", clsDate::NumberOfDaysInAYear(2024), 366);
	Check("NumberOfHoursInAYear 2023", clsDate::NumberOfHoursInAYear(2023), 8760);
	Check("NumberOfSecondsInAYear 2023", clsDate::NumberOfSecondsInAYear(2023), 31536000);
	Check("object NumberOfSecondsInAYear", clsDate(1, 1, 2023).NumberOfSecondsInAYear(), 31536000);
	Check("NumberOfDaysInAMonth Feb 2024", clsDate::NumberOfDaysInAMonth(2, 2024), 29);
	Check("DayOfWeek 27/11/2026", clsDate(27, 11, 2026).DayShortName(), string("Fri"));
	Check("IsValidDate 31/4/2024", clsDate::IsValidDate(clsDate(31, 4, 2024)), false);
	Check("IsValidDate 29/2/2024", clsDate::IsValidDate(clsDate(29, 2, 2024)), true);
	Check("string constructor", clsDate("25/12/2022").DateToString(), string("25/12/2022"));
	Check("bad string constructor does not crash", clsDate("5/5").IsValid(), true);
	Check("DaysFromTheBeginingOfTheYear", clsDate(1, 3, 2024).DaysFromTheBeginingOfTheYear(), 61);
	Check("constructor from day order", clsDate(60, 2024).DateToString(), string("29/2/2024"));
	Check("AddOneDay end of year", clsDate::AddOneDay(clsDate(31, 12, 2023)).DateToString(), string("1/1/2024"));
	{
		clsDate D(31, 1, 2023); D.IncreaseDateByOneMonth();
		Check("IncreaseDateByOneMonth 31/1", D.DateToString(), string("28/2/2023"));
	}
	{
		clsDate D(29, 2, 2024); D.IncreaseDateByOneYear();
		Check("IncreaseDateByOneYear 29/2/2024", D.DateToString(), string("28/2/2025"));
		D = clsDate(29, 2, 2024); D.IncreaseDateByXYears(4);
		Check("IncreaseDateByXYears(4) 29/2/2024", D.DateToString(), string("29/2/2028"));
		D = clsDate(29, 2, 2024); D.DecreaseDateByOneYear();
		Check("DecreaseDateByOneYear 29/2/2024", D.DateToString(), string("28/2/2023"));
		D = clsDate(1, 1, 2000); D.IncreaseDateByOneMillennium();
		Check("IncreaseDateByOneMillennium", D.DateToString(), string("1/1/3000"));
	}
	{
		clsDate D(1, 3, 2024); D.DecreaseDateByOneDay();
		Check("object DecreaseDateByOneDay", D.DateToString(), string("29/2/2024"));
		D = clsDate(1, 1, 2024); D.DecreaseDateByOneWeek();
		Check("object DecreaseDateByOneWeek", D.DateToString(), string("25/12/2023"));
		D = clsDate(1, 1, 2024); D.IncreaseDateByXWeeks(2);
		Check("object IncreaseDateByXWeeks", D.DateToString(), string("15/1/2024"));
		D = clsDate(28, 2, 2024); D.AddDays(2);
		Check("AddDays", D.DateToString(), string("1/3/2024"));
	}
	Check("GetDifferenceInDays", clsDate::GetDifferenceInDays(clsDate(1, 1, 2024), clsDate(1, 3, 2024)), 60);
	Check("GetDifferenceInDays negative", clsDate::GetDifferenceInDays(clsDate(1, 3, 2024), clsDate(1, 1, 2024)), -60);
	Check("GetDifferenceInDays same day + include end", clsDate::GetDifferenceInDays(clsDate(5, 5, 2024), clsDate(5, 5, 2024), true), 1);
	Check("DaysUntilTheEndOfMonth on the last day", clsDate(31, 1, 2024).DaysUntilTheEndOfMonth(), 1);
	Check("DaysUntilTheEndOfYear on 31/12", clsDate(31, 12, 2024).DaysUntilTheEndOfYear(), 1);
	Check("CalculateMyAgeInDays (old date, no overflow)", clsDate::CalculateMyAgeInDays(clsDate(1, 1, 1900)) > 40000, true);
	Check("IsWeekEnd Fri", clsDate(27, 11, 2026).IsWeekEnd(), true);
	Check("IsBusinessDay Sun", clsDate(29, 11, 2026).IsBusinessDay(), true);
	Check("CalculateBusinessDays", clsDate::CalculateBusinessDays(clsDate(29, 11, 2026), clsDate(6, 12, 2026)), 5);
	// vacation (weekend = Fri,Sat): Wed 1/11/2023 + 2 vacation days -> back on Sun 5/11/2023
	Check("VacationReturnDate", clsDate::CalculateVacationReturnDate(clsDate(1, 11, 2023), 2).DateToString(), string("5/11/2023"));
	Check("VacationReturnDate from weekend", clsDate::CalculateVacationReturnDate(clsDate(3, 11, 2023), 1).DateToString(), string("6/11/2023"));
	Check("CompareDates", (int)clsDate::CompareDates(clsDate(1, 1, 2024), clsDate(2, 1, 2024)), -1);
	Check("IsDateBetween", clsInputValidate::IsDateBetween(clsDate(5, 5, 2024), clsDate(1, 1, 2024), clsDate(1, 1, 2025)), true);

	// ---------------- clsUtil ----------------
	Check("Tabs(3)", clsUtil::Tabs(3), string("\t\t\t"));
	{
		string Enc = clsUtil::EncryptText("Hello World", 5);
		Check("Encrypt keeps length", Enc.length(), (size_t)11);
		Check("Decrypt(Encrypt)", clsUtil::DecryptText(Enc, 5), string("Hello World"));
	}
	Check("NumberToText 0", clsUtil::NumberToText(0), string("Zero"));
	Check("NumberToText 21", clsUtil::NumberToText(21), string("Twenty One"));
	Check("NumberToText 100", clsUtil::NumberToText(100), string("One Hundred"));
	Check("NumberToText 199", clsUtil::NumberToText(199), string("One Hundred Ninety Nine"));
	Check("NumberToText 1000", clsUtil::NumberToText(1000), string("One Thousand"));
	Check("NumberToText 1999", clsUtil::NumberToText(1999), string("One Thousand Nine Hundred Ninety Nine"));
	Check("NumberToText 999999", clsUtil::NumberToText(999999), string("Nine Hundred Ninety Nine Thousand Nine Hundred Ninety Nine"));
	Check("NumberToText 1000000", clsUtil::NumberToText(1000000), string("One Million"));
	Check("NumberToText 1999999", clsUtil::NumberToText(1999999), string("One Million Nine Hundred Ninety Nine Thousand Nine Hundred Ninety Nine"));
	Check("NumberToText 2147483647", clsUtil::NumberToText(2147483647), string("Two Billion One Hundred Forty Seven Million Four Hundred Eighty Three Thousand Six Hundred Forty Seven"));
	Check("NumberToText -45", clsUtil::NumberToText(-45), string("Minus Forty Five"));
	Check("NumberToText INT_MIN (no overflow)", clsUtil::NumberToText(-2147483647 - 1).substr(0, 9), string("Minus Two"));
	clsUtil::Srand();
	{
		bool AllOk = true;
		for (int i = 0; i < 500; i++)
		{
			int R = clsUtil::RandomNumber(5, 9);
			if (R < 5 || R > 9) AllOk = false;
		}
		Check("RandomNumber range", AllOk, true);
		Check("GenerateKey format", clsUtil::GenerateKey().length(), (size_t)19);
		Check("GenerateWord length", clsUtil::GenerateWord(clsUtil::MixChars, 7).length(), (size_t)7);
		Check("GetRandomCharacter(unknown type)", clsUtil::GetRandomCharacter((clsUtil::enCharType)9) >= 'A', true);
		for (int i = 0; i < 200; i++)
			if (!isdigit((unsigned char)clsUtil::GetRandomCharacter(clsUtil::Digit))) AllOk = false;
		Check("Digit chars", AllOk, true);
		int arr[100]; clsUtil::FillArrayWithRandomNumbers(arr, 10, 1, 5);
		clsUtil::ShuffleArray(arr, 10);
	}
	{
		int a = 1, b = 2; clsUtil::Swap(a, b);
		Check("Swap int", a * 10 + b, 21);
		clsDate d1(1, 1, 2000), d2(2, 2, 2002); clsUtil::Swap(d1, d2);
		Check("Swap dates", d1.DateToString(), string("2/2/2002"));
	}

	// ---------------- clsInputValidate (stdin is redirected to a string) ----------------
	Check("IsNumberBetween(int)", clsInputValidate::IsNumberBetween(5, 1, 10), true);
	Check("IsNumberBetween(double)", clsInputValidate::IsNumberBetween(10.5, 1.0, 10.0), false);
	{
		istringstream In("abc\n7\n99\n3\n2.5x\n4.5\n");
		streambuf* Old = cin.rdbuf(In.rdbuf());
		streambuf* OldOut = cout.rdbuf(); ostringstream Sink; cout.rdbuf(Sink.rdbuf());

		int N = clsInputValidate::ReadIntNumber();            // "abc" rejected -> 7
		int B = clsInputValidate::ReadIntNumberBetween(1, 10); // 99 rejected -> 3
		double D = clsInputValidate::ReadDblNumber("Enter:");  // 2.5 (then "x" stays in the buffer)
		cin.ignore(10, '\n');
		double D2 = clsInputValidate::ReadDblNumberBetween(1, 5); // 4.5

		cout.rdbuf(OldOut); cin.rdbuf(Old);
		Check("ReadIntNumber skips letters", N, 7);
		Check("ReadIntNumberBetween", B, 3);
		Check("ReadDblNumber", D, 2.5);
		Check("ReadDblNumberBetween", D2, 4.5);
	}
	{
		istringstream In("70000\n12\n");
		streambuf* Old = cin.rdbuf(In.rdbuf());
		streambuf* OldOut = cout.rdbuf(); ostringstream Sink; cout.rdbuf(Sink.rdbuf());
		short S = clsInputValidate::ReadShortNumberBetween(1, 100); // 70000 must NOT wrap into range
		cout.rdbuf(OldOut); cin.rdbuf(Old);
		Check("ReadShortNumberBetween rejects 70000", (int)S, 12);
	}

	cout << "\nPassed: " << Passed << "   Failed: " << Failed << endl;
	return Failed == 0 ? 0 : 1;
}
