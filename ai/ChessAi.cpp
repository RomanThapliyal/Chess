#include "ChessAi.hpp"


int ChessAi::evaluate(const Board& board){
    int whiteMaterial=0;
    int blackMaterial=0;

    for(int row=0;row<8;row++){
        for(int col=0;col<8;col++){
            Square sq{row,col};
            const Piece& piece=board.getPiece(sq);
            if(piece.color==Color::White){
                whiteMaterial+=getPointsOf(piece)+getPointForTable(piece,sq);
            }
            else if(piece.color==Color::Black){
                blackMaterial+=getPointsOf(piece)+getPointForTable(piece,sq);
            }
        }
    }

    int evaluation = whiteMaterial-blackMaterial;
    return evaluation;
}

Move ChessAi::findBestMove(ChessGame& game, const std::vector<Move>& legalMoves, int depth){

    Color aiColor = game.getTurn();
    int maxPoints=INT_MIN;
    int minPoints=INT_MAX;
    Move bestMoveWhite;
    Move bestMoveBlack;
    for(const Move& move:legalMoves){
        game.makeMove(move);
        int score = alphaBeta(game, depth-1,aiColor==Color::White ? maxPoints : INT_MIN,aiColor==Color::Black ? minPoints : INT_MAX);
        if(maxPoints<score){
            maxPoints=score;
            bestMoveWhite=move;
        }
        if(minPoints>score){
            minPoints=score;
            bestMoveBlack=move;
        }
        game.undoMove();
    }


    if(aiColor==Color::White) return bestMoveWhite;
    return bestMoveBlack;
}

int ChessAi::miniMax(ChessGame& game, int depth){
    if(depth == 0) return evaluate(game.getBoard());

    std::vector<Move> legalMoves=game.getAllLegalMoves();
    if(legalMoves.empty()){
        game.updateGameState();
        if(game.getGameState()==GameState::Checkmate){
            if(game.getTurn()==Color::White){
                return -100000;
            }
            return 100000;
        }
        if(game.getGameState()==GameState::Stalemate){
            return 0;
        }
    }

    Color currentTurn = game.getTurn();
    int bestScore = (currentTurn==Color::White)?(INT_MIN):(INT_MAX);

    for(auto& move:legalMoves){
        game.makeMove(move);
        int score = miniMax(game,depth-1);
        game.undoMove();
        bestScore = (currentTurn==Color::White)?(std::max(score,bestScore)):(std::min(score,bestScore));
    }

    return bestScore;
}

int ChessAi::alphaBeta(ChessGame& game, int depth, int alpha, int beta){
    if(depth==0) return evaluate(game.getBoard());

    
    std::vector<Move> legalMoves=game.getAllLegalMoves();
    if(legalMoves.empty()){
        game.updateGameState();
        if(game.getGameState()==GameState::Checkmate){
            if(game.getTurn()==Color::White){
                return -100000;
            }
            return 100000;
        }
        if(game.getGameState()==GameState::Stalemate){
            return 0;
        }
    }
    Color currentTurn = game.getTurn();
    if(currentTurn==Color::White){
        int bestScore=INT_MIN;
        for(auto& move:legalMoves){
            game.makeMove(move);
            int score = alphaBeta(game,depth-1,alpha,beta);
            /*thoughtLog.push_back(
                "Depth " + std::to_string(depth) +
                ": considered " + moveToString(move) +
                " -> score " + std::to_string(score)
            );*/
            game.undoMove();
            bestScore = std::max(score,bestScore);
            alpha = std::max(alpha,bestScore);
            if(beta<=alpha)
            break;
        }
        return bestScore;
    }
    else{
        int bestScore=INT_MAX;
        for(auto& move:legalMoves){
            game.makeMove(move);
            int score = alphaBeta(game,depth-1,alpha,beta);
            /*thoughtLog.push_back(
                "Depth " + std::to_string(depth) +
                ": considered " + moveToString(move) +
                " -> score " + std::to_string(score)
            );*/
            game.undoMove();
            bestScore = std::min(score,bestScore);
            beta = std::min(beta,bestScore);
            if(beta<=alpha)
            break;
        }
        return bestScore;
    }
}

// Piece-square tables, seen from White's side:
// row 0 is Black's back rank, row 7 is White's back rank.
int ChessAi::getPointForTable(const Piece& piece, Square sq){
    // Push forward, take the centre
    static const int pawnTable[8][8] = {
        {  0,   0,   0,   0,   0,   0,   0,   0},
        { 50,  50,  50,  50,  50,  50,  50,  50},
        { 10,  10,  20,  30,  30,  20,  10,  10},
        {  5,   5,  10,  25,  25,  10,   5,   5},
        {  0,   0,   0,  20,  20,   0,   0,   0},
        {  5,  -5, -10,   0,   0, -10,  -5,   5},
        {  5,  10,  10, -20, -20,  10,  10,   5},
        {  0,   0,   0,   0,   0,   0,   0,   0}
    };

    // Strong in the centre, weak on the edges
    static const int knightTable[8][8] = {
        {-50, -40, -30, -30, -30, -30, -40, -50},
        {-40, -20,   0,   0,   0,   0, -20, -40},
        {-30,   0,  10,  15,  15,  10,   0, -30},
        {-30,   5,  15,  20,  20,  15,   5, -30},
        {-30,   0,  15,  20,  20,  15,   0, -30},
        {-30,   5,  10,  15,  15,  10,   5, -30},
        {-40, -20,   0,   5,   5,   0, -20, -40},
        {-50, -40, -30, -30, -30, -30, -40, -50}
    };

    // Long diagonals, avoid corners
    static const int bishopTable[8][8] = {
        {-20, -10, -10, -10, -10, -10, -10, -20},
        {-10,   0,   0,   0,   0,   0,   0, -10},
        {-10,   0,   5,  10,  10,   5,   0, -10},
        {-10,   5,   5,  10,  10,   5,   5, -10},
        {-10,   0,  10,  10,  10,  10,   0, -10},
        {-10,  10,  10,  10,  10,  10,  10, -10},
        {-10,   5,   0,   0,   0,   0,   5, -10},
        {-20, -10, -10, -10, -10, -10, -10, -20}
    };

    // Love the 7th rank and central files
    static const int rookTable[8][8] = {
        {  0,   0,   0,   0,   0,   0,   0,   0},
        {  5,  10,  10,  10,  10,  10,  10,   5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        { -5,   0,   0,   0,   0,   0,   0,  -5},
        {  0,   0,   0,   5,   5,   0,   0,   0}
    };

    // Mild pull to the centre
    static const int queenTable[8][8] = {
        {-20, -10, -10,  -5,  -5, -10, -10, -20},
        {-10,   0,   0,   0,   0,   0,   0, -10},
        {-10,   0,   5,   5,   5,   5,   0, -10},
        { -5,   0,   5,   5,   5,   5,   0,  -5},
        {  0,   0,   5,   5,   5,   5,   0,  -5},
        {-10,   5,   5,   5,   5,   5,   0, -10},
        {-10,   0,   5,   0,   0,   0,   0, -10},
        {-20, -10, -10,  -5,  -5, -10, -10, -20}
    };

    // Middlegame: stay home and castle
    static const int kingTable[8][8] = {
        {-30, -40, -40, -50, -50, -40, -40, -30},
        {-30, -40, -40, -50, -50, -40, -40, -30},
        {-30, -40, -40, -50, -50, -40, -40, -30},
        {-30, -40, -40, -50, -50, -40, -40, -30},
        {-20, -30, -30, -40, -40, -30, -30, -20},
        {-10, -20, -20, -20, -20, -20, -20, -10},
        { 20,  20,   0,   0,   0,   0,  20,  20},
        { 20,  30,  10,   0,   0,  10,  30,  20}
    };

    // Mirror the rows for Black
    if(piece.color==Color::Black) sq.row=7-sq.row;

    switch(piece.type){
        case PieceType::Pawn: return pawnTable[sq.row][sq.col];
        case PieceType::Knight: return knightTable[sq.row][sq.col];
        case PieceType::Bishop: return bishopTable[sq.row][sq.col];
        case PieceType::Rook: return rookTable[sq.row][sq.col];
        case PieceType::Queen: return queenTable[sq.row][sq.col];
        case PieceType::King: return kingTable[sq.row][sq.col];

        default: return 0;
    }
}

int ChessAi::getPointsOf(const Piece& piece){
    switch(piece.type){
        case PieceType::Pawn: return 100;
        case PieceType::Bishop: return 330;
        case PieceType::Knight: return 320;
        case PieceType::Rook: return 500;
        case PieceType::King: return 800;
        case PieceType::Queen: return 900;

        default: return 0;
    }
}

std::string ChessAi::moveToString(const Move& move) {
    return "(" +
        std::to_string(move.from.row) + "," +
        std::to_string(move.from.col) + ") -> (" +
        std::to_string(move.to.row) + "," +
        std::to_string(move.to.col) + ")";
}