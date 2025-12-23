#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <limits>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

enum class Color { NONE, WHITE, BLACK };
enum class Type { NONE, MAN, KING };

class Piece {
private:
    Color color;
    Type type;
    
public:
    Piece(Color c = Color::NONE, Type t = Type::NONE) : color(c), type(t) {}
    
    Color getColor() const { return color; }
    Type getType() const { return type; }
    
    void promoteToKing() { type = Type::KING; }
    bool isEmpty() const { return color == Color::NONE; }
    
    char getSymbol() const {
        if (color == Color::WHITE) {
            return (type == Type::MAN) ? 'o' : 'Q';
        } else if (color == Color::BLACK) {
            return (type == Type::MAN) ? 'x' : 'Q';
        }
        return ' ';
    }
};

class Board {
private:
    static const int SIZE = 8;
    Piece grid[SIZE][SIZE];
    Color currentPlayer;
    int whiteCaptured;
    int blackCaptured;
    bool canContinueMove;
    int lastMoveRow;
    int lastMoveCol;
    int captureCount;
    
public:
    Board() : currentPlayer(Color::WHITE), whiteCaptured(0), blackCaptured(0), 
              canContinueMove(false), lastMoveRow(-1), lastMoveCol(-1), captureCount(0) {
        initializeBoard();
    }
    
    void initializeBoard() {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                grid[i][j] = Piece();
            }
        }
        
        for (int row = 0; row < 3; row++) {
            for (int col = (row % 2 == 0) ? 1 : 0; col < SIZE; col += 2) {
                grid[row][col] = Piece(Color::BLACK, Type::MAN);
            }
        }
        
        for (int row = 5; row < SIZE; row++) {
            for (int col = (row % 2 == 0) ? 1 : 0; col < SIZE; col += 2) {
                grid[row][col] = Piece(Color::WHITE, Type::MAN);
            }
        }
    }
    
    void printBoard() const {
        #ifdef _WIN32
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        #endif
        
        cout << "=====================================\n";
        cout << "  СЧЕТ: Чёрные: " << whiteCaptured << " | Белые: " << blackCaptured << "\n";
        cout << "=====================================\n\n";
        
        cout << "    ";
        for (int col = 0; col < SIZE; col++) {
            cout << col + 1 << "   ";
        }
        cout << endl;
        
        cout << "  ┌";
        for (int col = 0; col < SIZE; col++) {
            cout << "───";
            if (col < SIZE - 1) cout << "┬";
        }
        cout << "┐" << endl;
        
        for (int row = 0; row < SIZE; row++) {
            cout << row + 1 << " │";
            
            for (int col = 0; col < SIZE; col++) {
                bool isDark = (row + col) % 2 == 1;
                
                #ifdef _WIN32
                if (isDark) {
                    SetConsoleTextAttribute(hConsole, 8);
                } else {
                    SetConsoleTextAttribute(hConsole, 7);
                }
                #endif
                
                char symbol = grid[row][col].getSymbol();
                
                #ifdef _WIN32
                if (!grid[row][col].isEmpty()) {
                    if (grid[row][col].getColor() == Color::WHITE) {
                        SetConsoleTextAttribute(hConsole, 15);
                    } else {
                        SetConsoleTextAttribute(hConsole, 12);
                    }
                } else {
                    if (isDark) {
                        SetConsoleTextAttribute(hConsole, 8);
                    } else {
                        SetConsoleTextAttribute(hConsole, 7);
                    }
                }
                #endif
                
                cout << " " << symbol << " ";
                
                #ifdef _WIN32
                SetConsoleTextAttribute(hConsole, 7);
                #endif
                
                if (col < SIZE - 1) {
                    cout << "│";
                }
            }
            
            #ifdef _WIN32
            SetConsoleTextAttribute(hConsole, 7);
            #endif
            cout << "│ " << row + 1;
            
            if (row < SIZE - 1) {
                cout << endl << "  ├";
                for (int col = 0; col < SIZE; col++) {
                    cout << "───";
                    if (col < SIZE - 1) cout << "┼";
                }
                cout << "┤";
            }
            cout << endl;
        }
        
        cout << "  └";
        for (int col = 0; col < SIZE; col++) {
            cout << "───";
            if (col < SIZE - 1) cout << "┴";
        }
        cout << "┘" << endl;
        
        cout << "    ";
        for (int col = 0; col < SIZE; col++) {
            cout << col + 1 << "   ";
        }
        cout << endl;
        
        if (canContinueMove) {
            cout << "\nУ вас есть возможность взять еще шашку.\n";
            cout << "Текущий игрок: " 
                 << (currentPlayer == Color::WHITE ? "Белые (o/Q)" : "Черные (x/Q)") 
                 << "\n";
            cout << "Взято шашек: " << captureCount << "\n";
        } else {
            cout << "\nТекущий игрок: " 
                 << (currentPlayer == Color::WHITE ? "Белые (o/Q)" : "Черные (x/Q)") 
                 << endl;
        }
    }
    
    bool isValidPosition(int row, int col) const {
        return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
    }
    
    bool isDarkSquare(int row, int col) const {
        return (row + col) % 2 == 1;
    }
    
    bool canCaptureFrom(int row, int col) const {
        if (!isValidPosition(row, col) || grid[row][col].isEmpty()) {
            return false;
        }
        
        Color pieceColor = grid[row][col].getColor();
        Type pieceType = grid[row][col].getType();
        
        if (pieceType == Type::MAN) {
            vector<pair<int, int>> directions = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
            
            for (auto dir : directions) {
                int middleRow = row + dir.first;
                int middleCol = col + dir.second;
                int targetRow = row + 2 * dir.first;
                int targetCol = col + 2 * dir.second;
                
                if (isValidPosition(middleRow, middleCol) && 
                    isValidPosition(targetRow, targetCol)) {
                    
                    if (!grid[middleRow][middleCol].isEmpty() &&
                        grid[middleRow][middleCol].getColor() != pieceColor &&
                        grid[targetRow][targetCol].isEmpty()) {
                        return true;
                    }
                }
            }
        } else if (pieceType == Type::KING) {
            vector<pair<int, int>> directions = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
            
            for (auto dir : directions) {
                int step = 1;
                bool foundEnemy = false;
                int enemyRow = -1, enemyCol = -1;
                
                while (true) {
                    int checkRow = row + step * dir.first;
                    int checkCol = col + step * dir.second;
                    
                    if (!isValidPosition(checkRow, checkCol)) break;
                    
                    if (!grid[checkRow][checkCol].isEmpty()) {
                        if (grid[checkRow][checkCol].getColor() == pieceColor) {
                            break;
                        } else {
                            if (!foundEnemy) {
                                foundEnemy = true;
                                enemyRow = checkRow;
                                enemyCol = checkCol;
                            } else {
                                break;
                            }
                        }
                    }
                    step++;
                }
                
                if (foundEnemy) {
                    int behindRow = enemyRow + dir.first;
                    int behindCol = enemyCol + dir.second;
                    
                    while (isValidPosition(behindRow, behindCol)) {
                        if (!grid[behindRow][behindCol].isEmpty()) {
                            break;
                        } else {
                            return true;
                        }
                        behindRow += dir.first;
                        behindCol += dir.second;
                    }
                }
            }
        }
        
        return false;
    }
    
    bool checkKingPath(int fromRow, int fromCol, int toRow, int toCol) const {
        int rowDiff = toRow - fromRow;
        int colDiff = toCol - fromCol;
        
        if (abs(rowDiff) != abs(colDiff)) return false;
        
        int rowStep = (rowDiff > 0) ? 1 : -1;
        int colStep = (colDiff > 0) ? 1 : -1;
        
        for (int i = 1; i < abs(rowDiff); i++) {
            int checkRow = fromRow + i * rowStep;
            int checkCol = fromCol + i * colStep;
            
            if (!grid[checkRow][checkCol].isEmpty()) {
                return false;
            }
        }
        
        return true;
    }
    
    bool checkKingCapturePath(int fromRow, int fromCol, int toRow, int toCol, 
                              int& capturedRow, int& capturedCol) const {
        int rowDiff = toRow - fromRow;
        int colDiff = toCol - fromCol;
        
        if (abs(rowDiff) != abs(colDiff)) return false;
        
        int rowStep = (rowDiff > 0) ? 1 : -1;
        int colStep = (colDiff > 0) ? 1 : -1;
        int enemyCount = 0;
        
        for (int i = 1; i < abs(rowDiff); i++) {
            int checkRow = fromRow + i * rowStep;
            int checkCol = fromCol + i * colStep;
            
            if (!grid[checkRow][checkCol].isEmpty()) {
                if (grid[checkRow][checkCol].getColor() == grid[fromRow][fromCol].getColor()) {
                    return false;
                } else {
                    enemyCount++;
                    capturedRow = checkRow;
                    capturedCol = checkCol;
                    
                    for (int j = i + 1; j < abs(rowDiff); j++) {
                        int afterRow = fromRow + j * rowStep;
                        int afterCol = fromCol + j * colStep;
                        if (!grid[afterRow][afterCol].isEmpty()) {
                            return false;
                        }
                    }
                }
            }
        }
        
        return (enemyCount == 1);
    }
    
    bool movePiece(int fromRow, int fromCol, int toRow, int toCol) {
        fromRow--;
        fromCol--;
        toRow--;
        toCol--;
        
        if (!isValidPosition(fromRow, fromCol) || !isValidPosition(toRow, toCol)) {
            cout << "Неверные координаты! Используйте значения от 1 до 8.\n";
            return false;
        }
        
        if (grid[fromRow][fromCol].isEmpty()) {
            cout << "На начальной позиции нет шашки!\n";
            return false;
        }
        
        Piece& fromPiece = grid[fromRow][fromCol];
        
        if (canContinueMove) {
            if (fromRow != lastMoveRow || fromCol != lastMoveCol) {
                cout << "Вы должны продолжить ход той же шашкой!\n";
                return false;
            }
        }
        
        if (fromPiece.getColor() != currentPlayer) {
            cout << "Это не ваша шашка!\n";
            return false;
        }
        
        if (!grid[toRow][toCol].isEmpty()) {
            cout << "Целевая клетка занята!\n";
            return false;
        }
        
        if (!isDarkSquare(toRow, toCol)) {
            cout << "Шашки ходят только по темным клеткам!\n";
            return false;
        }
        
        bool isCapture = false;
        int capturedRow = -1, capturedCol = -1;
        
        if (fromPiece.getType() == Type::MAN) {
            int rowDiff = toRow - fromRow;
            int colDiff = toCol - fromCol;
            
            if (abs(rowDiff) == 1 && abs(colDiff) == 1) {
                if (currentPlayer == Color::WHITE && rowDiff == -1) {
                    isCapture = false;
                } else if (currentPlayer == Color::BLACK && rowDiff == 1) {
                    isCapture = false;
                } else {
                    cout << "Обычная шашка может ходить только вперед!\n";
                    cout << "Белые ходят вверх, черные - вниз.\n";
                    return false;
                }
            } else if (abs(rowDiff) == 2 && abs(colDiff) == 2) {
                capturedRow = fromRow + rowDiff / 2;
                capturedCol = fromCol + colDiff / 2;
                
                if (!isValidPosition(capturedRow, capturedCol) ||
                    grid[capturedRow][capturedCol].isEmpty() ||
                    grid[capturedRow][capturedCol].getColor() == currentPlayer) {
                    cout << "Невозможно выполнить ход!\n";
                    return false;
                }
                isCapture = true;
            } else {
                cout << "Неверный ход для обычной шашки!\n";
                cout << "Обычная шашка ходит на одну клетку вперед по диагонали.\n";
                cout << "Для взятия нужно перепрыгнуть через шашку противника.\n";
                return false;
            }
        } else if (fromPiece.getType() == Type::KING) {
            if (checkKingPath(fromRow, fromCol, toRow, toCol)) {
                isCapture = false;
            } else if (checkKingCapturePath(fromRow, fromCol, toRow, toCol, capturedRow, capturedCol)) {
                isCapture = true;
            } else {
                cout << "Неверный ход для дамки!\n";
                cout << "Дамка ходит на любое количество клеток по диагонали.\n";
                cout << "Для взятия нужно перепрыгнуть через шашку противника.\n";
                return false;
            }
        }
        
        grid[toRow][toCol] = fromPiece;
        grid[fromRow][fromCol] = Piece();
        
        if (isCapture) {
            grid[capturedRow][capturedCol] = Piece();
            
            if (currentPlayer == Color::WHITE) {
                blackCaptured++;
            } else {
                whiteCaptured++;
            }
            
            captureCount++;
            
            cout << "Шашка противника сбита! ";
            cout << "Взято шашек: " << captureCount << "\n";
            
            bool canContinueCapture = canCaptureFrom(toRow, toCol);
            
            if (canContinueCapture && captureCount > 1) {
                canContinueMove = true;
                lastMoveRow = toRow;
                lastMoveCol = toCol;
                cout << "Продолжайте серию взятий!\n";
                return true;
            } else {
                canContinueMove = false;
                captureCount = 0;
                lastMoveRow = -1;
                lastMoveCol = -1;
            }
        }
        
        if (grid[toRow][toCol].getType() == Type::MAN) {
            if ((currentPlayer == Color::WHITE && toRow == 0) ||
                (currentPlayer == Color::BLACK && toRow == SIZE - 1)) {
                grid[toRow][toCol].promoteToKing();
                cout << "Шашка превратилась в дамку!\n";
                canContinueMove = false;
                captureCount = 0;
            }
        }
        
        if (!isCapture || !canContinueMove) {
            canContinueMove = false;
            captureCount = 0;
            lastMoveRow = -1;
            lastMoveCol = -1;
            currentPlayer = (currentPlayer == Color::WHITE) ? Color::BLACK : Color::WHITE;
        }
        
        return true;
    }
    
    Color getCurrentPlayer() const {
        return currentPlayer;
    }
    
    bool canContinue() const {
        return canContinueMove;
    }
    
    bool hasGameEnded() {
        int whiteCount = 0, blackCount = 0;
        
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (grid[i][j].getColor() == Color::WHITE) whiteCount++;
                else if (grid[i][j].getColor() == Color::BLACK) blackCount++;
            }
        }
        
        if (whiteCount == 0) {
            cout << "\n=====================================\n";
            cout << "  ПОБЕДА! Победили черные!\n";
            cout << "  Финальный счет: Черные сбили " << whiteCaptured << " шашек\n";
            cout << "=====================================\n";
            return true;
        }
        if (blackCount == 0) {
            cout << "\n=====================================\n";
            cout << "  ПОБЕДА! Победили белые!\n";
            cout << "  Финальный счет: Белые сбили " << blackCaptured << " шашек\n";
            cout << "=====================================\n";
            return true;
        }
        
        bool hasValidMoves = false;
        for (int row = 0; row < SIZE; row++) {
            for (int col = 0; col < SIZE; col++) {
                if (!grid[row][col].isEmpty() && 
                    grid[row][col].getColor() == currentPlayer) {
                    
                    Type pieceType = grid[row][col].getType();
                    
                    vector<pair<int, int>> directions = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
                    
                    for (auto dir : directions) {
                        if (pieceType == Type::MAN) {
                            if (currentPlayer == Color::WHITE && dir.first == 1) continue;
                            if (currentPlayer == Color::BLACK && dir.first == -1) continue;
                            
                            int newRow = row + dir.first;
                            int newCol = col + dir.second;
                            if (isValidPosition(newRow, newCol) && 
                                grid[newRow][newCol].isEmpty() &&
                                isDarkSquare(newRow, newCol)) {
                                hasValidMoves = true;
                                break;
                            }
                        } else {
                            int step = 1;
                            while (true) {
                                int newRow = row + step * dir.first;
                                int newCol = col + step * dir.second;
                                
                                if (!isValidPosition(newRow, newCol)) break;
                                
                                if (!grid[newRow][newCol].isEmpty()) break;
                                
                                if (isDarkSquare(newRow, newCol)) {
                                    hasValidMoves = true;
                                    break;
                                }
                                step++;
                            }
                            if (hasValidMoves) break;
                        }
                    }
                    
                    if (canCaptureFrom(row, col)) {
                        hasValidMoves = true;
                    }
                }
                if (hasValidMoves) break;
            }
            if (hasValidMoves) break;
        }
        
        if (!hasValidMoves) {
            cout << "\n=====================================\n";
            cout << "  НИЧЬЯ! " 
                 << (currentPlayer == Color::WHITE ? "белых" : "черных") 
                 << " нет возможных ходов.\n";
            cout << "  Финальный счет: Белые сбили " << whiteCaptured 
                 << ", Черные сбили " << blackCaptured << "\n";
            cout << "=====================================\n";
            return true;
        }
        
        return false;
    }
};

class Game {
private:
    Board board;
    
    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
public:
    void play() {
        cout << "=======================\n";
        cout << "        ШАШКИ         \n";
        cout << "=======================\n";
        cout << "Символы:\n";
        cout << "  Белые: o (шашка), Q (дамка)\n";
        cout << "  Черные: x (шашка), Q (дамка)\n";
        cout << "\nУправление:\n";
        cout << "Вводите ходы в формате: строка1 столбец1 строка2 столбец2\n";
        cout << "Пример: 6 3 4 5 (ход с позиции 6 строка, 3 столбец на 4 строка, 5 столбец)\n";
        cout << "Для выхода введите: 0 0 0 0\n\n";
        
        while (!board.hasGameEnded()) {
            board.printBoard();
            
            int fromRow, fromCol, toRow, toCol;
            
            if (board.canContinue()) {
                cout << "\nПродолжайте серию взятий (от 1 до 8): ";
            } else {
                cout << "\nВведите ход (от 1 до 8): ";
            }
            
            if (!(cin >> fromRow >> fromCol >> toRow >> toCol)) {
                cout << "Ошибка ввода! Пожалуйста, вводите только числа.\n";
                clearInput();
                continue;
            }
            
            if (fromRow == 0 && fromCol == 0 && toRow == 0 && toCol == 0) {
                cout << "Игра завершена.\n";
                break;
            }
            
            if (fromRow < 1 || fromRow > 8 || fromCol < 1 || fromCol > 8 ||
                toRow < 1 || toRow > 8 || toCol < 1 || toCol > 8) {
                cout << "Координаты должны быть от 1 до 8!\n";
                clearInput();
                continue;
            }
            
            if (!board.movePiece(fromRow, fromCol, toRow, toCol)) {
                cout << "Неверный ход. Попробуйте снова.\n";
                clearInput();
            } else {
                clearInput();
            }
            
            cout << "-----------------------------\n";
        }
        
        board.printBoard();
        
        cout << "\nНажмите Enter для выхода...";
        cin.get();
    }
};

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(65001);
    #endif
    
    Game game;
    game.play();
    return 0;
}