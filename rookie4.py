"""Rookie Season, episode 4: the Rookie that finishes the fight.
Needs: pip install chess, and rookie2.py (episode 2) in the same folder"""
import random
import chess
from rookie2 import look

looked_at = 0                                        # how many boards it has looked at

def takes(board):
    """Moves that take a piece, or turn a pawn into one. In check, every move counts."""
    if board.is_check():
        return list(board.legal_moves)
    return [m for m in board.legal_moves if board.is_capture(m) or m.promotion]

def finish_fight(board, best, enough, deep=0):
    """Don't stop while pieces are being taken."""
    global looked_at
    looked_at += 1
    if not any(board.legal_moves) or deep > 8:
        return look(board, board.turn)
    if not board.is_check():
        best = max(best, look(board, board.turn))    # nobody HAS to take
    for move in takes(board):
        if best >= enough:
            break                                    # can't matter any more, so skip the rest
        board.push(move)
        best = max(best, -finish_fight(board, -enough, -best, deep + 1))
        board.pop()
    return best

def ask(board, steps, best=-9999, enough=9999, fight=True):
    """My best move, if you always answer with the worst for me."""
    global looked_at
    if not any(board.legal_moves):
        looked_at += 1
        return look(board, board.turn)
    if steps == 0:
        if fight:
            return finish_fight(board, best, enough)
        looked_at += 1
        return look(board, board.turn)
    looked_at += 1
    for move in sorted(board.legal_moves, key=board.is_capture, reverse=True):
        board.push(move)
        best = max(best, -ask(board, steps - 1, -enough, -best, fight))
        board.pop()
        if best >= enough:
            break                                    # one bad surprise is enough
    return best

def best_moves(board, steps, fight):
    score = {}
    for move in list(board.legal_moves):
        board.push(move)
        score[move] = -ask(board, steps - 1, fight=fight)
        board.pop()
    top = max(score.values())
    return [m for m in score if score[m] > top - 1e-6], top

def asks_once(board):                return random.choice(best_moves(board, 2, False)[0])
def asks_once_then_fights(board):    return random.choice(best_moves(board, 2, True)[0])
def asks_twice(board):               return random.choice(best_moves(board, 4, False)[0])

if __name__ == "__main__":
    boards = {
        "The knight it gives away": "r1bqk1nr/pppp1ppp/2n5/2b1p3/2B1P3/5N2/PPPP1PPP/RNBQK2R w KQkq - 4 4",
        "Turing's last move, 1952": "1rr3k1/p4ppp/3p4/1q2p2b/4P2P/2BQ1PR1/1PPK1P2/3R4 w - - 0 29"}
    for title, fen in boards.items():
        board = chess.Board(fen)
        print(title, board, sep="\n")
        for name, fight in (("asks once", False), ("asks once, then finishes the fight", True)):
            moves, top = best_moves(board, 2, fight)
            names = [board.san(m) for m in moves]
            print(f"  {name}: {len(names)} best: {', '.join(names[:6])}{' ...' if len(names) > 6 else ''}")
        print()
