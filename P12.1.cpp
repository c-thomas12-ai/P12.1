#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

void pressEnterToContinue();
bool readFromFile(string pixarMovies);
bool readFromCSVFile(string pixarMovies);

int main() {
	cout << "Lab 12: intro to text files" << endl;
	string fileName;
	getline(cin, fileName);
	readFromCSVFile(fileName);
	pressEnterToContinue();

	return 0;
}

bool readFromFile(string pixarMovies) {
		ifstream openedFile;

		string movieTitle;
		int movieYear;

		openedFile.open(pixarMovies);
		if (openedFile.fail()) {
			cout << "File could not be opened \n";
			return false;
		}
		else {
			while (true) {
				openedFile >> movieTitle >> movieYear;
				if (openedFile.fail()) {
					cout << "End of data stream.\n";
					break;
				}
				cout << movieTitle << ":" << movieYear << endl;
			}

			openedFile.close();
			return true;
		}
	}
	
bool readFromCSVFile(string pixarMovies) {
	ifstream openFile;
	istringstream textLine;

	string movieInfo;
	string movieTitle;
	string movieDirector;
	string movieYear;

	openFile.open(pixarMovies);

	if (openFile.fail()) {
		cout << "Error opening file " << pixarMovies << endl;
		return false;
	}
	else {
		cout << endl;
		while (true) {
			getline(openFile, movieInfo);
			if (openFile.fail()) {
				break;
			}
			else {
				textLine.clear();
				textLine.str(movieInfo);
				getline(textLine, movieTitle, ',');
				getline(textLine, movieYear, ',');

				vector<string>directorList;
				string director;
				while (getline(textLine, director, ',')) {
					directorList.push_back(director);
				}
				
				movieDirector = directorList[0];
				if (directorList[1].length() > 1) {
					for (int i = 1; i < directorList.size(); i++) {
						movieDirector = movieDirector + " and " + directorList[i];
					}
				}
				cout << movieTitle << "is a" << movieYear << " film directed by " << movieDirector << endl;
			}
			
		}
		openFile.close();
		cout << endl;
		return true;
	}
}
void pressEnterToContinue() {
		cout << "Press enter to continue" << endl;
		cin.clear();
		while (cin.get() != '\n') continue;
}	