/*******************************************************************************
** File:    project1.cpp
** Project: CMSC 202, Fall 2024, Spot the Difference
** Author:  Christian Wilkins
** Date:    9/26/2024
** Section: 11
** E-mail:  cwilkin2@umbc.edu
**
** The program generates an image based on a text file and allows the user to
** play "Spot the Difference" with a new image and a randomly generated differ-
** ent character.
**
**
******************************************************************************/


#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;
const int ROWS = 10; //number of rows for the grid
const int COLUMNS = 21; //number of columns for the grid


//Function Name: mainMenu
//Pre-conditions: None
//Post-conditions: Returns the user's choice of action
double mainMenu();


//Function Name: loadFile
//Pre-conditions: A filename, the game array, row length, and if the picture is loaded
//Post-conditions: Loaded game array
bool loadFile(string fileName, char gameCoords[][COLUMNS], int ROWS, bool loaded);


//Function Name: cleanArray
//Pre-conditions: Gamefile array and row length
//Post-conditions: Gamefile array with only spaces as characters
void cleanArray(char gameCoords[][COLUMNS], int ROWS);


//Function Name: displayArt
//Pre-conditions: Requires an array with the coordinates of the entire gameMap and row length
//Post-conditions: The picture is printed to the terminal
void displayArt(char gameCoords[][COLUMNS], int ROWS);


//Function Name: playGame
//Pre-conditions: Requires an array with the coordinates of the entire gameMap and row Length
//Post-conditions: Restored game array
void playGame(char gameCoords[][COLUMNS], int ROWS);


//Function Name: guessChange
//Pre-conditions: Requires and x coordinate and y coordinate of the change
//Post-conditions: None
void guessChange(int xCoord, int yCoord);


int main() 
{
    //Getting the user's choice and creating variables
    string fileName;
    int choice = mainMenu();
    char gameCoords[ROWS][COLUMNS];

    //Checks whether a string has been loaded
    bool loaded = false; 

    //Loop to detect when the player wants to exit
    while (choice != 4)
    {
        switch(choice)
        {
            //Loads the file and sets loaded to true
            case 1:
                cout << "What is the name of the data file to import?" << endl;
                cin >> fileName;
                loaded = loadFile(fileName, gameCoords, ROWS, loaded);
                break;
            //Checks if the file is loaded and displays the art
            case 2:
                if (loaded == true) 
                {
                    displayArt(gameCoords, ROWS);
                } 
                else 
                {
                    cout << "No file loaded." << endl;
                }
                break;
            //Checks if the file is loaded and begins the gameloop
            case 3:
                if (loaded == true) 
                {
                    playGame(gameCoords, ROWS);
                }
                else 
                {
                    cout << "No file loaded." << endl;
                }
                break;
        }
        choice = mainMenu();
    }
    cout << "Thank you for playing the Spot the Difference Game" << endl;
}


//Function that displays and asks user what they want to do
double mainMenu()
{
    int userChoice = 0;
    //Loop for input validation
    while (userChoice < 1 || userChoice > 4) 
    {
        cout << "What would you like to do?" << endl;
        cout << "1. Load ASCII Art from File" << endl;
        cout << "2. Display Art" << endl;
        cout << "3. Play Game" << endl;
        cout << "4. Exit" << endl;
        cin >> userChoice;
    }
    return userChoice;
}


//Function that loads the picture into a readable string
bool loadFile(string fileName, char gameCoords[][COLUMNS], int ROWS, bool loaded) 
{
    int xCoord;
    int yCoord;
    char picture;
    const int MAX_LENGTH = 100; //The max length of any of the three pictures
    ifstream gameFile;
    gameFile.open(fileName);

    //To check if the gamefile has not loaded
    if(!gameFile) 
    {
        cout << "No file loaded." << endl;
        loaded = false;
        return loaded;
    }

    else 
    {
        //Creating arrays with the max length
        int i = 0;
        int totalX[MAX_LENGTH];
        int totalY[MAX_LENGTH];
        char totalP[MAX_LENGTH];

        //Initializing arrays with the data from the txt file
        while (gameFile >> xCoord >> yCoord >> picture) 
        {
            totalX[i] = xCoord;
            totalY[i] = yCoord;
            totalP[i] = picture;
            //increment to keep track of the actual length of the "real" data
            i++;
        }

        //These arrays are to hold the data from the text file and be the same
        //length as the number of entries from the file
        int lastX[i]; 
        int lastY[i]; 
        char lastP[i];

        //To erase any garbage data or old picture from the array
        cleanArray(gameCoords, ROWS);

        //Incrementing until the actual length of the text file and loading
        //the appropriate coordinates and characters from the long arrays
        for (int n=0; n < i; n++) 
        {
            lastX[n] = totalX[n];  
            lastY[n] = totalY[n];
            lastP[n] = totalP[n];
        }

        //Initializing the game array with the proper coordinates from the 
        //properly sized array
        for (int c=0; c < i; c++)
        {
            gameCoords[lastX[c]][lastY[c]] = lastP[c];
        }

        gameFile.close();

        cout << "Done"<< endl;
        loaded = true;
        return loaded;
    }
}


//Function that "clears" the contents of the array
void cleanArray(char gameCoords[][COLUMNS], int ROWS) 
{
    int rows = 0;
    int columns = 0;
    //replaces each character in the array with a space so that it looks  blank
    for (rows = 0; rows < ROWS; rows++) 
    {
        for (columns = 0; columns < COLUMNS; columns++) 
        {
            gameCoords[rows][columns] = ' ';
        }
    }
}


//Function that displays the art on a grid
void displayArt(char gameCoords[][COLUMNS], int ROWS) 
{
    int rows = 0;
    int columns = 0;
    const int END_COLUMNS = 20; //last position before a new line char needed

    for (rows = 0; rows < ROWS; rows++) 
    {
        //displays the column numbers
        if (rows == 0) 
        {
            cout << "   0  1  2  3  4  5  6  7  8  9";
            cout << " 10 11 12 13 14 15 16 17 18 19 20";
            cout << endl;
        }

        for (columns = 0; columns < COLUMNS; columns++) 
        {
            //Displays the row number and a space so everything in the grid is 
            //correctly positioned and readable
            if (columns == 0) 
            {
                cout << rows << "  ";
                cout << gameCoords[rows][columns];
            }
            //Printing out the new line so the array appears as a grid
            else if (columns == END_COLUMNS) 
            {
                cout << gameCoords[rows][columns];
                cout << "\n";
            }
            else 
            {
                cout << "  " << gameCoords[rows][columns];
            }
        }
    }
}


//Function that changes and displays the new board
void playGame(char gameCoords[][COLUMNS], int ROWS) 
{
    const int MAX_ASCII = 126; //Max value of the desired ascii characters
    const int MIN_ASCII = 33; //Min value of the desired ascii characters
    const int MAX_X = 9; //Max value of the desired X value
    const int MIN_X = 0; //Min value of the desired X value
    const int MAX_Y = 20; //Max value of the desired Y value
    const int MIN_Y = 0; //Min value of the desired Y value

    //To display the original picture
    displayArt(gameCoords, ROWS);

    //To get a random seed
    srand(time(NULL));

    //Selecting a random ascii character, x coordinate, and y coordinate
    char asciiChar = (rand() % (MAX_ASCII + 1 - MIN_ASCII)) + MIN_ASCII;
    int changedX = (rand() % (MAX_X + 1 - MIN_X)) + MIN_X;
    int changedY = (rand() % (MAX_Y + 1 - MIN_Y)) + MIN_Y;

    //Get the original char at the changed coords to restore the picture later
    char originalChar = gameCoords[changedX][changedY];

    //Changing the game array and displaying it
    gameCoords[changedX][changedY] = asciiChar;
    displayArt(gameCoords, ROWS);

    //Running the guessChange function so the user can play the game
    guessChange(changedX, changedY);

    //Restoring the picture as it originally was
    gameCoords[changedX][changedY] = originalChar;
}


//Function that allows the user to guess the coordinates of the changed spot
void guessChange(int xCoord, int yCoord) 
{
    int userX = 0;
    int userY = 0;
    int testIncrement = 0;

    do 
    {
        //If the increment is greater than 0 it means the loop has run at least
        //once. If it is greater than 0 it means the user guessed wrong on
        //on their last attempt
        if (testIncrement > 0) 
        {
            cout << "That is incorrect!" << endl;
        }

        //For the user to give their choice of x coordinate
        cout << "What row is the change in? " << endl;
        cin >> userX;

        //Input validation
        while (userX < 0 || userX > ROWS) 
        {
            cout << "Invalid position, please try again." << endl;
            cin >> userX;
        }

        //For the user to give their choice of y coordinate
        cout << "What column is the change in? " << endl;
        cin >> userY;

        //Input validation
        while (userY < 0 || userY > COLUMNS) 
        {
            cout << "Invalid position, please try again." << endl;
            cin >> userY;
        }

        testIncrement++;
    }
    while (userX != xCoord || userY != yCoord);

    cout << "You are correct!" << endl;
}
