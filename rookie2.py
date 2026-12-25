"""Rookie Season, episode 2: the new Rookie. It knows its own prices and checks your best reply.
Needs: pip install chess"""
import random
import chess

# learned from its own games, with a pawn as 1
PRICE = {chess.PAWN: 1, chess.KNIGHT: 1.61, chess.BISHOP: 2.89,
         chess.ROOK: 4.85, chess.QUEEN: 12.30, chess.KING: 0}

def count(board, me):
    """How many pawns ahead am I?"""
    return sum(PRICE[piece.piece_type] * (1 if piece.color == me else -1)
               for piece in board.piece_map().values())

def look(board, me):
    """Count the pieces, unless the game is already over."""
    if not any(board.legal_moves):
        if not board.is_check():
            return 0                                  # stalemate
        return -1000 if board.turn == me else 1000    # checkmate
    return count(board, me)

def worst_case(board, move):
    """What's the WORST you could do to me after this move?"""
    me = board.turn
    after = board.copy()
    after.push(move)
    replies = list(after.legal_moves)
    if not replies:
        return look(after, me)
    worst = 1000
    for reply in replies:
        after.push(reply)
        worst = min(worst, look(after, me))
        after.pop()
    return worst

def pick_move(board):
    moves = list(board.legal_moves)
    random.shuffle(moves)                             # so ties are picked at random
    return max(moves, key=lambda move: worst_case(board, move))

if __name__ == "__main__":
    # the board from the video: one pawn is free, the other is guarded by a queen
    board = chess.Board("1n3rk1/r4ppp/8/qp3p1P/1b1P4/4P3/2P3K1/2B2QNR w - - 0 20")
    print(board)
    for name in ("f1f5", "f1b5"):
        move = chess.Move.from_uci(name)
        print(board.san(move), "worst case:", round(worst_case(board, move), 2))
    print("The Rookie plays", board.san(pick_move(board)))
