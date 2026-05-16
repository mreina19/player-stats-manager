#include <iostream>
#include <stdexcept>    //exceptions
#include <limits>       //numeric_limits<streamsize>::max()
#include <string>       //string type
#include <vector>       //vector type
#include <sstream>      //toStr() function
#include <iomanip>      //setprecision()

#include "professional_player.h"

using namespace std;

enum class BoxStyle { Error, Warning, Success, Negative, Info };

//Returns a string (number) with two decimal cases
string toStr(float val, int decimals = 2) {
	ostringstream oss;
	oss << fixed << setprecision(decimals) << val;
	return oss.str();
}

//ANSI color codes
namespace Color {
	const string Reset = "\033[0m";     //Default color
	const string Red = "\033[31m";
	const string Green = "\033[32m";
	const string Yellow = "\033[33m";
	const string Magenta = "\033[35m";
	const string Cyan = "\033[36m";
}

//Prints a colored, prefixed message to the console using ANSI color codes.
void printMsg(const vector<string>& lines, BoxStyle style = BoxStyle::Info)
{
	string prefix, color;

	switch (style)
	{
		case BoxStyle::Error:
			prefix = "[!!] ";
			color = Color::Red;
			break;

		case BoxStyle::Warning:
			prefix = "[!] ";
			color = Color::Magenta;
			break;

		case BoxStyle::Success:
			prefix = "[+] ";
			color = Color::Green;
			break;

		case BoxStyle::Negative:
			prefix = "[-] ";
			color = Color::Yellow;
			break;

		case BoxStyle::Info:
		default:
			prefix = "[i] ";
			color = Color::Cyan;
			break;
	}

	cout << color;

	//First line gets the prefix, remaining lines are indented with spaces to align
	for (size_t i = 0; i < lines.size(); ++i)
		cout << (i == 0 ? prefix : string(prefix.size(), ' ')) << lines[i] << "\n";

	//After printing, the console text is reset to the default color
	cout << Color::Reset;
}


void printMenu()
{
	cout << "----------------------------------\n"
		 << "1- Add goals.\n"
		 << "2- Add a match.\n"
		 << "3- Check number of goals.\n"
		 << "4- Check number of matches.\n"
		 << "5- Check goals/game average.\n"
	     << "6- Check expected monthly salary.\n"
		 << "7- Exit program.\n\n" 
		 << "Option: ";
}

//Executes the selected operation
void executeOperation(short const opc, ProfessionalPlayer& player) 
{
	switch (opc) 
	{
		case 1:
		{
			size_t goals;

			if (!player.matchPending()) {
				printMsg({ "You need to add a match first before you can add goals.\n" }, BoxStyle::Warning);
				break;
			}

			while (true)
			{
				printMsg({ "You have to select a number between 1 and 13.\n" });
				cout << "Number of goals: ";

				try
				{
					cin >> goals;
					player.addGoals(goals);
					printMsg({ goals > 1 ? "You scored " + to_string(goals) + " goals.\n" : "You scored 1 goal.\n" }, BoxStyle::Success);
					break;
				}
				catch (const ios_base::failure& e) {
					printMsg({ "Error: Invalid input. Please try again.\n" }, BoxStyle::Error);
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
				}
				catch (const exception& e) {
					printMsg({ string("Error: ") + e.what() + "\n" }, BoxStyle::Error);
				}
			}

			break;
		}
		
		case 2: 
			try {
				player.addMatch();
			}
			catch (const logic_error& e) {
				printMsg({ string("Error: ") + e.what() + "\n" }, BoxStyle::Error);
				break;
			}

			printMsg({ "You played one more match.\n" });

			break; 
			
		case 3: 
			printMsg({ "Goals: " + to_string(player.goals()) + "\n" });
			break;
		
		case 4:
			printMsg({ "Matches: " + to_string(player.matches()) + "\n" });
			break; 
		
		case 5: 
			printMsg({ "Goals/Game average: " + toStr(player.goalsAverage()) + "\n" });
			break; 
		
		case 6: 
			printMsg({
				"Expected monthly salary: " + toStr(player.wage()) + ".",
				"A new season has begun.\n" }, BoxStyle::Success
			);

			break;
		
		case 7: 
			cout << "Program ended."; 
			break; 
		
		default: 
			printMsg({ "You have to select a number between 1-7.\n" }, BoxStyle::Warning);
			break; 
	} 
}

int main()
{

	ProfessionalPlayer player("Miguel", 900);

	short opc;

	//Enable exceptions for failbit and badbit
	cin.exceptions(ios::failbit | ios::badbit);

	do
	{
		printMenu();

		try {
			cin >> opc;
		}
		catch (const ios_base::failure &e)
		{
			printMsg({ "Error: Invalid input. Please enter a number.\n" }, BoxStyle::Error);

			//Clear the error and discard bad input
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			// Skip to next iteration
			continue;
		}

		executeOperation(opc, player);

	} while (opc != 7);

	return 0;
}
