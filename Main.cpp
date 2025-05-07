//
// Created by jamis on 4/29/2025.
//
#include <iostream>
#include "Cache.h"
#include "CSVReader.cpp"
using namespace std;

Cache<string> cities;
Cache<string> recent;
int choice = 1;
string city;
string countryCode;
int population;

int main(){
  Cache<string> recent;
  int choice = 1;
//Prompt the user for a city name and country code.
//Display the population from either the cache (if present) or by reading from the CSV.
//Repeat until the user chooses to exit the program.
  string inClientFile = "world_cities.csv"; //Grabs the file from this folder
  vector<vector<string>> cityComma = CSVReader::readCSV(inClientFile); //Reads the file contents
while (true) {
  cout << "What would you like to do?" << endl << "1 - Search for City" << endl << "2 - Check recently-searched cities" << endl <<
    "3 - Upload a CSV to the list" << endl << "4 - Add a city to the list" << endl
  << "5 - Show full city list (WARNING: LONG)" << endl << "6 - Delete a list" << endl << "7 - Exit program" << endl;
  cin >> choice;
  switch (choice) {
    case 1:
      cout << "Enter the city name: " << endl;
      cin >> city;
      cout << "Enter the country code: " << endl;
      cin >> countryCode;
      population = recent.find(std::move(city), std::move(countryCode));
    if (population != 0) {
      population = cities.find(std::move(city), std::move(countryCode));
    } else {
      cout << "The city was in your recent history." << endl;
    }
    if (population != 0) {
      cout << "The city " << city << " does not exist in the list. Perhaps you should add it to the list?" << endl << endl;
    } else {
      cout << "The Population of " << city << " is " << population << endl << endl;
      recent.push(std::move(city), std::move(countryCode), population);
    }
      city = "";
      countryCode = "";
      population = 0;
      break;
    case 2:
      cout << "Your ten most recent cities are: " << endl;
      recent.showAll();
      break;
    case 3:
      cout << "Looking for CSV..." << endl;
      cout << "..." << endl;
      for (int i = 1; i < cityComma.size(); i++) {
        vector<string> cityInfo = cityComma[i];
        //int cityPop(string cityInfo[2], size_t position = 0, int base = 10);
        cities.push(std::move(cityInfo[1]), std::move(cityInfo[0]), std::move(cityInfo[2]));
      }
      break;
    case 4:
      cout << "Enter city name: ";
      cin >> city;
      cout << "Enter country code: ";
      cin >> countryCode;
      cout << "Enter population (Make sure it's a number!): ";
      cin >> population;
      cities.push(std::move(city), std::move(countryCode), population);
      city = "";
      countryCode = "";
      population = 0;
      recent.rear();
      break;
    case 5:
      cout << "List of cities: " << endl;
      cities.showAll();
      break;
    case 6:
      cout << "Which list would you like to clear?" << endl << "1 - Recently-searched cities" << endl << "2 - Full City List" << endl;
      cin >> choice;
    if (choice == 1) {
      recent.clear();
      cout << "Recent History Deleted!" << endl;
    } else {
      cities.clear();
      cout << "Full City History Deleted!" << endl;
    }
      break;
    case 7:
      cout << "Thank you for using the City!" << endl << endl;
      return 0;
      break;
    default:
      cout << "try agian" << endl << endl;
      return 0;
    }

  }
}