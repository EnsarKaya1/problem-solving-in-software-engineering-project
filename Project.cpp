//*****************************************Student Name : Ensar Kaya************************************************************
//******************************Honor Code : I wrote (made) this code by myself.************************************************

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>

// Structure to hold coordinates
struct Point{
	
	int r; //Row
	int c; //Column
	
};

// Function Prototypes
void showMenu();
void createBoard();
void analyzeBoard();


using namespace std;

int main()
{
	srand(time(0));
	
    int choice;
    do {
        showMenu();
        
        if(!(cin >> choice)){
        	cout << endl << "Invalid choice! Please try again." << endl;
        	cin.clear();
        	cin.ignore(1000 , '\n');
        	choice = 0;
        	continue;
		}

        switch (choice) {

            case 1: 
                createBoard();
                break;

            case 2: 
                analyzeBoard();
                break;

            case 3:
                cout << endl << "Program is being terminated...";
				break;

            default:
                cout << endl << "Invalid choice! Please try again.";
                break;

        }

        cout << endl;
    } while (choice != 3);

    return 0;
}

void showMenu() {
	
	cout << "-----------------------------------------------------------" << endl;

    cout << "1. Create Board" << endl;

    cout << "2. Show Output" << endl;

    cout << "3. Exit" << endl;
    
    cout << "-----------------------------------------------------------" << endl;

    cout << "Choice : ";
}

// Generate a board with random parameters and write it to a text file
void createBoard() {

    int N = rand() % 26 + 5; // N: Between 5 and 30

    int max_q = 2 * N;
    int q = rand() % max_q + 1; // q: Between 1 and 2*N
	
	// x: Between 0 and (N-q)
	// Note: If (N-q) is negative, I added a check to ensure the number of obstacles is 0.
    int limit_x = (N - q) > 0 ? (N - q) : 0; 
    int x = 0;
    if (limit_x > 0) {
        x = rand() % (limit_x + 1);
    }
	
	// Creating a dynamic 2D array
    char** tempBoard = new char* [N];

    for (int i = 0; i < N; i++) {
        tempBoard[i] = new char[N];
        
        for (int j = 0; j < N; j++) {

            tempBoard[i][j] = '0';

        }
    }
	
	// Place the queens (Q)
    int placed_q = 0;
    while (placed_q < q) {

        int r = rand() % N;
        int c = rand() % N;

        if (tempBoard[r][c] == '0') {
            tempBoard[r][c] = 'Q';
            placed_q++;
        }

    }
	
	// Place the obstacles (X)
    int placed_x = 0;
    while (placed_x < x) {

        int r = rand() % N;
        int c = rand() % N;

        if (tempBoard[r][c] == '0') {
            tempBoard[r][c] = 'X';
            placed_x++;
        }

    }
	
	// Writing to the input.txt file
    ofstream outFile("input.txt");
    if (!outFile) {
        cerr << "Error creating input.txt." << endl;
    }
    else {
        for (int i=0; i<N; i++) {
            for (int j = 0; j < N; j++) {
                outFile << tempBoard[i][j];
            }
            outFile << endl;
        }
        cout << endl << "New board created in 'input.txt'!" << endl;
        cout << "Size: " << N << "x" << N << endl << "Queens: " << q << endl << "Obstacles: " << x << endl;
    }

    outFile.close();
	
	// Memory clean-up
    for (int i = 0; i < N; i++) {
        delete[] tempBoard[i];
    }
    
    delete[] tempBoard;
	
}

void analyzeBoard(){
	
	ifstream inFile("input.txt");
	if(!inFile){
		cout << "Please create a board first!" << endl;
		return;
	}
	
	// Finding the N dimension from the text file
	string line;
	int N = 0;
	if(getline(inFile, line)){
		N = (int)line.length(); // The length of the first line gives N.
	}
	
	inFile.clear();
	inFile.seekg(0); // Return to the beginning of the text file
	
	if(N == 0){
		cout << "File is empty or invalid!" << endl;
		return;
	}
	
	// Dynamic Memory Allocation
	char** board = new char*[N];
	// Logical matrix for marking accessible locations
	bool** reachable = new bool*[N];
	
	for(int i=0 ; i<N ; i++){
		
		board[i] = new char[N];
		reachable[i] = new bool[N];
		
		for(int j=0 ; j<N ;j++){
			reachable[i][j] = false; // None of them were accessible at first.
		}
		
	}
	
	// Dynamic Arrays
	// The maximum size can be (N*N); we are using a dynamic array.
	Point* queens = new Point[N*N];
	Point* obstacles = new Point[N*N];
	
	int qCount = 0;
	int xCount = 0;
	
	// Read the text file and fill in the matrix.
	for(int i=0 ; i<N ; i++){
		getline(inFile , line);
		
		for(int j=0 ; j<N ; j++){
			board[i][j] = line[j];
			
			if(board[i][j] == 'Q'){
				queens[qCount].r = i;
				queens[qCount].c = j;
				qCount++;
			}
			
			else if(board[i][j] == 'X'){
				obstacles[xCount].r = i;
				obstacles[xCount].c = j;
				xCount++;
			}
		}
	}
	
	inFile.close();
	
	// Queen Moves
	// 8 Directions: Up, Down, Left, Right and 4 Diagonals
	int dr[] = {-1 , -1 , -1 , 0 , 0 , 1 , 1 , 1};
	int dc[] = {-1 , 0 , 1 , -1 , 1 , -1 , 0 , 1};
	
	for(int k=0 ; k<qCount ; k++){
		
		int startR = queens[k].r;
		int startC = queens[k].c;
		
		// Loop for each direction
		for(int d=0 ; d<8 ; d++){
			
			int r = startR + dr[d];
			int c = startC + dc[d];
			
			
			while(true){
				
				// Did it go beyond the boundaries of the board?
				if(r<0 || r>=N || c<0 || c>=N){
					break;
				}
				
				// Did it hit an Obstacle (X) or another Queen (Q)?
				if(board[r][c]=='X' || board[r][c]=='Q'){
					break;
				}
				
				// If you've come this far, you can go to this square.
				reachable[r][c] = true;
				
				// Next step (continue in the same direction)
				r += dr[d];
				c += dc[d];
			}
		}
	}
	
	int totalReachable = 0;
	
	// We only add '+' to the empty spaces; leave Q and X as they are.
	for(int i=0 ; i<N ; i++){
		
		for(int j=0 ; j<N ; j++){
			
			if(reachable[i][j]){
				totalReachable++;
				
				if(board[i][j] == '0'){
					board[i][j] = '+';
				}
			}
		}
	}
	
	// Print to Screen(Console) and Save to output.txt.
	cout << endl << "Board Size: " << N << "x" << N << endl;
	cout << "Number of Queens: " << qCount << endl;
	cout << "Number of Obstacles: " << xCount << endl;
	
	cout << "Queen Positions: ";
	for(int i=0 ; i<qCount ; i++){
		cout << "(" << queens[i].r+1 << "," << queens[i].c+1 << ") ";
	}
	cout << endl;
	
	cout << "Obstacle Positions: ";
	for(int i=0 ; i<xCount ; i++){
		cout << "(" << obstacles[i].r+1 << "," << obstacles[i].c+1 << ") ";
	}
	cout << endl;
	
	cout << "Total Reachable Squares: " << totalReachable << endl;
	
	cout << "Reachable Points: ";
	for(int i=0 ; i < N ; i++){
		for(int j=0 ; j < N ; j++){
			if(reachable[i][j]){
				cout << "(" << i+1 << "," << j+1 << ") "; 
			}
		}
	}
	
	cout << endl << endl << "-----------------------------------------------------------" << endl;
	
	cout << endl << "CHESS BOARD: " << endl;
	
	cout << endl << "Q - Queens" << endl << "X - Obstacles" << endl << "0 - Empty/Unreachable Cells" << endl << "+ - Possible Movements" << endl;
	
	cout << endl << "-----------------------------------------------------------" << endl << endl;
	
	for(int i=0 ; i<N ; i++){
		for(int j=0 ; j<N ; j++){
			cout << board[i][j] << " ";
		}
		cout << endl;
	}
	
	// --- File Output (output.txt) ---
	ofstream outFile("output.txt");
	outFile << "Board Size: " << N << "x" << N << endl;
	outFile << "Number of Queens: " << qCount << endl;
	outFile << "Number of Obstacles: " << xCount << endl;
	
	outFile << "Queen Positions: ";
	for(int i=0 ; i<qCount ; i++){
		outFile << "(" << queens[i].r+1 << "," << queens[i].c+1 << ") ";
	}
	outFile << endl;
	
	outFile << "Obstacle Positions: ";
	for(int i=0 ; i<xCount ; i++){
		outFile << "(" << obstacles[i].r+1 << "," << obstacles[i].c+1 << ") ";
	}
	outFile << endl;
	
	outFile << "Total Reachable Squares: " << totalReachable << endl;
	
	outFile << "Reachable Points: ";
	for(int i=0 ; i < N ; i++){
		for(int j=0 ; j < N ; j++){
			if(reachable[i][j]){
				outFile << "(" << i+1 << "," << j+1 << ") "; 
			}
		}
	}
	
	outFile << endl << "CHESS BOARD: " << endl;
	for(int i=0 ; i<N ; i++){
		for(int j=0 ; j<N ; j++){
			outFile << board[i][j] << " ";
		}
		outFile << endl;
	}
	
	outFile.close();
	
	// Memory Deallocation
	for(int i=0 ; i<N ; i++){
		delete[] board[i];
		delete[] reachable[i];
	}
	
	delete[] board;
	delete[] reachable;
	delete[] queens;
	delete[] obstacles;
	
}

