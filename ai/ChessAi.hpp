#pragma once
#include "ChessGame.hpp"

class ChessAi{
    public:
    int evaluate(const Board& board);
    Move findBestMove(ChessGame& game, const std::vector<Move>& legalMoves, int depth);
    int miniMax(ChessGame& game, int depth);
    int alphaBeta(ChessGame& game, int depth, int alpha, int beta);

    private:
    //std::vector<std::string> thoughtLog;
    int getPointsOf(const Piece& piece);
    int getPointForTable(const Piece& piece, Square sq);
    std::string moveToString(const Move& move);
};