//
// Created by jamis on 4/29/2025.
//
#include <iostream>
#include "Cache.h"
#include "CVSReader.cpp"
using namespace std;

Cache<string> recent;
int choice = 1;
string city;
string countryCode;

int main(){
//Prompt the user for a city name and country code.
//Display the population from either the cache (if present) or by reading from the CSV.
//Repeat until the user chooses to exit the program.
while (true) {
  cout << "What would you like to do?" << endl << "1 - Enter a city" << endl << "2 - Check recent cities" << endl << "3 - Exit program" << endl;
  cin >> choice;
  switch (choice) {
    case 1:
      cout << "Enter city name: ";
      cin >> city;
      cout << "Enter country code: ";
      cin >> countryCode;
      //Show city and add to cache
      break;
    case 2:
      cout << "Your recent cities are: " << endl;

      break;
    case 3:
      cout << "Thank you for using the City!" << endl << endl;
      return 0;
    }

  }
}