/*******************************************************
 * Автор: Тенц Ангелина                                *
 * Вариант: 27                                         *
 * Название: Исключения, тестирование и отладка        *
 *******************************************************/

#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>

using namespace std;

int parseInteger(string text) {
  if (text.empty()) {
    throw invalid_argument("empty line instead of a number");
  }
  size_t used = 0;
  int value = stoi(text, &used);
  if (used != text.size()) {
    throw invalid_argument("extra symbols after the number");
  }
  return value;
}

void readFile(string fileName, int& initial, int& final) {
  ifstream file(fileName);
  if (!file) {
    throw runtime_error("failed to open file");
  }
  string line1;
  string line2;
  if (!getline(file, line1) || !getline(file, line2)) {
	throw runtime_error("two lines required");
  }
  string extraLine;
  if (getline(file, extraLine)) {
	throw runtime_error("extra line");

  }
  int lineNumber = 1;
  try {
	initial = parseInteger(line1);
	lineNumber = 2;
	final = parseInteger(line2);

  }
  catch (invalid_argument& error) {
    throw invalid_argument("Line " + to_string(lineNumber) + ": " + error.what());
  }
}

int consumption(int initial, int final) {
  int minReading, maxReading;
  
  minReading = 0;
  maxReading = 10000;

  if (initial < minReading || initial > maxReading) {
    throw out_of_range("initial must be from 0 to 10000 m3");
  }

  if (final < minReading || final > maxReading) {
	throw out_of_range("final must be from 0 to 10000 m3");
  }

  if (final < initial) {
	throw out_of_range("final must be greater than or equal to initial");
  }

  return final - initial;
}

int main() {
  string fileName;
  cout << "Enter file name: ";

  try {
	if (!getline(cin, fileName)) {
	  throw runtime_error("File name is not specified");
	}

	int initial = 0;
	int final = 0;
	int waterConsumption;

	readFile(fileName, initial, final);

	waterConsumption = consumption(initial, final);

    cout << "Water consumption: " << waterConsumption << "m^3";

  }
  catch (invalid_argument& error) {
	cerr << "Invalid number format: " << error.what() << "\n";
	  return 1;
  }
  catch (out_of_range& error) {
    cerr << "Invalid value: " << error.what() << "\n";
	return 1;
  }
  catch (runtime_error& error) {
	cerr << "Error working with file: " << error.what() << "\n";
	return 1;
  }
}