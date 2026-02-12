#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

void printBoard(char arr[3][3]);
bool positionToIndex(char arr[3][3], char c, char position, int user[3][3]); // returns false if position occupied
char randomNo();
void winAlgo(char arr[3][3], char cUser, char cComp, int used[3][3], int userMove);
bool gameOver(char arr[3][3], char cUser, char cComp, int &user, int &comp, int used[3][3]);

int main(){
    srand(time(0));
    int used[3][3] = {0};

    int a;
    cout << "To play with the computer press 1 & to play with a friend press 0 : ";
    cin >> a;

    if(a == 1){
    // Character input
    char cUser, cComp;
    cout << "Enter 'X' for cross or 'O' for circle : ";
    cin >> cUser;
    cUser = toupper(cUser);

    // Character of Computer
    switch (cUser){
    case 'X':
        cComp = 'O';
        break;
    case 'O':
        cComp = 'X';
        break;
    }

    // board
    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}};
    printBoard(board);

    // move from user 1
    char userMove;
    cout << "\nEnter position of board to place " << cUser << " : ";
    cin >> userMove;
    cout << endl;

    // update board
    positionToIndex(board, cUser, userMove, used);
    printBoard(board);

    // computer choose randomly 
    char compMove;
    do{
        if(used[1][1] == 0){
            compMove = '5';
            break;
        }
        compMove = randomNo();
    } while(!positionToIndex(board, cComp, compMove, used));

    // update board
    positionToIndex(board, cComp, compMove, used);
    cout << "\nComputer makes its move :\n" << endl;
    printBoard(board);

    // real game starts
    int user = 0, comp = 0;
    while(!gameOver(board, cUser, cComp, user, comp, used)){
        // move from user 2
        cout << "\nEnter position of board to place " << cUser << " : ";
        cin >> userMove;
        cout << endl;

        // update board
        positionToIndex(board, cUser, userMove, used);
        printBoard(board);

        // check if game over
        if(gameOver(board, cUser, cComp, user, comp, used)){
            break;
        }

        // computer choose 2
        winAlgo(board, cUser, cComp, used, userMove);
        cout << "\nComputer makes its move :\n" << endl;
        printBoard(board);
    }
    cout << "\nGAME OVER\n" << endl;
    if(user == 1){
        cout << "Congratulations! You win.\n" << endl;
    }
    else if(comp == 1){
        cout << "Sorry! You lose.\n" << endl;
    }
    else if(comp == -1){
        cout << "Good Game! Its a draw!\n" << endl;
    }
    }
    else if(a == 0){
    // user 1 = user, user 2 = comp (let)

    // Character input for P1
    char cUser, cComp;
    cout << "Enter 'X' for cross or 'O' for circle : ";
    cin >> cUser;
    cUser = toupper(cUser);

    // Character of P2
    switch(cUser){
    case 'X':
        cComp = 'O';
        break;
    case 'O':
        cComp = 'X';
        break;
    }

    // board
    char board[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}};
    printBoard(board);

    // real game starts
    char userMove, compMove ;
    int user = 0, comp = 0;
    while(!gameOver(board, cUser, cComp, user, comp, used)){
        // move from user 1
        cout << "Enter position of board to place " << cUser << " : ";
        cin >> userMove;

        // update board
        positionToIndex(board, cUser, userMove, used);
        printBoard(board);

        if(gameOver(board, cUser, cComp, user, comp, used)){
            break;
        }

        // move from user 2
        cout << "Enter position of board to place " << cComp << " : ";
        cin >> compMove;

        // update board
        positionToIndex(board, cComp, compMove, used);
        printBoard(board);
    }
    cout << "GAME OVER\n" << endl;
    if(user == 1){
        cout << "Congratulations! You win Player 1." << endl;
        cout << "Sorry! You lose Player 2.\n" << endl;
    }
    else if(comp == 1){
        cout << "Sorry! You lose Player 1." << endl;
        cout << "Congratulations! You win Player 2.\n" << endl;
    }
    else if(comp == -1){
        cout << "Good Game! Its a draw!\n" << endl;
    }
    }
    return 0;
}

void printBoard(char arr[3][3]){
    cout << endl;
    for (int i = 0; i < 3; i++)
    {
        cout << " " << arr[i][0] << " | " << arr[i][1] << " | " << arr[i][2] << "\n";
        if (i < 2)
            cout << "---|---|---\n";
    }
    cout << endl;
}

char randomNo(){
    int num = (rand() % 9) + 1;
    return '0' + num;
}

bool positionToIndex(char arr[3][3], char c, char position, int used[3][3]){
    int i, j;
    switch (position)
    {
    case '1':
        i = 0;
        j = 0;
        break;
    case '2':
        i = 0;
        j = 1;
        break;
    case '3':
        i = 0;
        j = 2;
        break;
    case '4':
        i = 1;
        j = 0;
        break;
    case '5':
        i = 1;
        j = 1;
        break;
    case '6':
        i = 1;
        j = 2;
        break;
    case '7':
        i = 2;
        j = 0;
        break;
    case '8':
        i = 2;
        j = 1;
        break;
    case '9':
        i = 2;
        j = 2;
        break;
    }
    if(used[i][j] == 0){
        arr[i][j] = c;
        used[i][j] = 1;
        return true;
    }
    return false;
}

bool gameOver(char arr[3][3], char cUser, char cComp, int &user, int &comp, int used[3][3]){
    for(int i = 0; i < 3; i++){
        // 3 same in row
        if((arr[i][0] == cUser && arr[i][1] == cUser && arr[i][2] == cUser) || (arr[i][0] == cComp && arr[i][1] == cComp && arr[i][2] == cComp)){
            if(arr[i][0] == cUser){
                user = 1;
            }
            else{
                comp = 1;
            }
            return true;
        }

        // 3 same in coloumn
        if((arr[0][i] == cUser && arr[1][i] == cUser && arr[2][i] == cUser) || (arr[0][i] == cComp && arr[1][i] == cComp && arr[2][i] == cComp)){
            if(arr[0][i] == cUser){
                user = 1;
            }
            else{
                comp = 1;
            }
            return true;
        }
    }

    // 3 same in diagonal
    // '\'
    if((arr[0][0] == cUser && arr[1][1] == cUser && arr[2][2] == cUser) || (arr[0][0] == cComp && arr[1][1] == cComp && arr[2][2] == cComp)){
        if(arr[0][0] == cUser){
            user = 1;
        }
        else{
            comp = 1;
        }
        return true;
    }
    // '/'
    else if((arr[2][0] == cUser && arr[1][1] == cUser && arr[0][2] == cUser) || (arr[2][0] == cComp && arr[1][1] == cComp && arr[0][2] == cComp)){
        if(arr[2][0] == cUser){
            user = 1;
        }
        else{
            comp = 1;
        }
        return true;
    }
    // draw
    int c = 0;
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(used[i][j] == 1){
                c++;
            }
        }
    }
    if(c == 9){
        comp = -1;
        return true;
    }
    return false;
}

void winAlgo(char arr[3][3], char cUser, char cComp, int used[3][3], int userMove){
    // Try to win first
    for(int i = 0; i < 3; i++){
        // row check
        if(arr[i][0] == cComp && arr[i][1] == cComp && used[i][2] != 1){
            arr[i][2] = cComp;
            used[i][2] = 1;
            return;
        }
        if(arr[i][0] == cComp && arr[i][2] == cComp && used[i][1] != 1){
            arr[i][1] = cComp;
            used[i][1] = 1;
            return;
        }
        if(arr[i][1] == cComp && arr[i][2] == cComp && used[i][0] != 1){
            arr[i][0] = cComp;
            used[i][0] = 1;
            return;
        }

        // col check
        if(arr[0][i] == cComp && arr[1][i] == cComp && used[2][i] != 1){
            arr[2][i] = cComp;
            used[2][i] = 1;
            return;
        }
        if(arr[0][i] == cComp && arr[2][i] == cComp && used[1][i] != 1){
            arr[1][i] = cComp;
            used[1][i] = 1;
            return;
        }
        if(arr[1][i] == cComp && arr[2][i] == cComp && used[0][i] != 1){
            arr[0][i] = cComp;
            used[0][i] = 1;
            return;
        }
    }

    // diagonals win
    if(arr[0][0] == cComp && arr[1][1] == cComp && used[2][2] != 1){
        arr[2][2] = cComp;
        used[2][2] = 1;
        return;
    }
    if(arr[0][0] == cComp && arr[2][2] == cComp && used[1][1] != 1){
        arr[1][1] = cComp;
        used[1][1] = 1;
        return;
    }
    if(arr[1][1] == cComp && arr[2][2] == cComp && used[0][0] != 1){
        arr[0][0] = cComp;
        used[0][0] = 1;
        return;
    }
    if(arr[2][0] == cComp && arr[1][1] == cComp && used[0][2] != 1){
        arr[0][2] = cComp;
        used[0][2] = 1;
        return;
    }
    if(arr[2][0] == cComp && arr[0][2] == cComp && used[1][1] != 1){
        arr[1][1] = cComp;
        used[1][1] = 1;
        return;
    }
    if(arr[0][2] == cComp && arr[1][1] == cComp && used[2][0] != 1){
        arr[2][0] = cComp;
        used[2][0] = 1;
        return;
    }

    // Try to block user next
    for(int i = 0; i < 3; i++){
        // row block
        if(arr[i][0] == cUser && arr[i][1] == cUser && used[i][2] != 1){
            arr[i][2] = cComp;
            used[i][2] = 1;
            return;
        }
        if(arr[i][0] == cUser && arr[i][2] == cUser && used[i][1] != 1){
            arr[i][1] = cComp;
            used[i][1] = 1;
            return;
        }
        if(arr[i][1] == cUser && arr[i][2] == cUser && used[i][0] != 1){
            arr[i][0] = cComp;
            used[i][0] = 1;
            return;
        }

        // col block
        if(arr[0][i] == cUser && arr[1][i] == cUser && used[2][i] != 1){
            arr[2][i] = cComp;
            used[2][i] = 1;
            return;
        }
        if(arr[0][i] == cUser && arr[2][i] == cUser && used[1][i] != 1){
            arr[1][i] = cComp;
            used[1][i] = 1;
            return;
        }
        if(arr[1][i] == cUser && arr[2][i] == cUser && used[0][i] != 1){
            arr[0][i] = cComp;
            used[0][i] = 1;
            return;
        }
    }

    // diagonal block
    if(arr[0][0] == cUser && arr[1][1] == cUser && used[2][2] != 1){
        arr[2][2] = cComp;
        used[2][2] = 1;
        return;
    }
    if(arr[0][0] == cUser && arr[2][2] == cUser && used[1][1] != 1){
        arr[1][1] = cComp;
        used[1][1] = 1;
        return;
    }
    if(arr[1][1] == cUser && arr[2][2] == cUser && used[0][0] != 1){
        arr[0][0] = cComp;
        used[0][0] = 1;
        return;
    }
    if(arr[2][0] == cUser && arr[1][1] == cUser && used[0][2] != 1){
        arr[0][2] = cComp;
        used[0][2] = 1;
        return;
    }
    if(arr[2][0] == cUser && arr[0][2] == cUser && used[1][1] != 1){
        arr[1][1] = cComp;
        used[1][1] = 1;
        return;
    }
    if(arr[0][2] == cUser && arr[1][1] == cUser && used[2][0] != 1){
        arr[2][0] = cComp;
        used[2][0] = 1;
        return;
    }

    // else random move
    char compMove;
    do{
        compMove = randomNo();
    } while(!positionToIndex(arr, cComp, compMove, used));
    positionToIndex(arr, cComp, compMove, used);
}
