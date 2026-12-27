"""Rookie Season, episode 5: the Rookie with a brain. 8 neurons, 6,161 numbers.
Needs: pip install chess numpy, and brain.npz, rookie4.py and rookie2.py in the same folder"""
import chess
import numpy as np
import rookie4

numbers = np.load("brain.npz")
prices = numbers["prices"]        # 768 inputs x 8 neurons
bias   = numbers["bias"]          # one for each neuron
loud   = numbers["loud"]          # how loud each neuron's vote is
last   = numbers["last"]          # one more bias, at the very end
count  = rookie4.look             # the old way: count the pieces

def inputs(board, me):
    """Which of the 768 inputs are on? My pieces first, then yours, always seen from my side."""
    on = []
    for square, piece in board.piece_map().items():
        kind = piece.piece_type - 1 + (0 if piece.color == me else 6)
        on.append(kind * 64 + (square if me else square ^ 56))
    return on

def brain(board, me):
    if not any(board.legal_moves):
        return count(board, me)
    mine   = prices[inputs(board, me)]
    total  = mine.sum(axis=0) + bias
    speaks = np.maximum(0, total)
    return speaks @ loud + last
# line 2: is the game already over? Then there's nothing to guess.
# mine: the prices of the pieces on this board. total: each neuron adds up its own, plus its bias.
# speaks: ReLU, below zero it says nothing. Last line: add up the votes, louder ones count more.

def chance(score):
    return 100 / (1 + np.exp(-score))                       # the squash: sigmoid

rookie4.look = brain
# don't count. Ask the brain.

def only_looks(board):             return rookie4.best_moves(board, 1, False)
def looks_and_asks(board):         return rookie4.best_moves(board, 2, True)

if __name__ == "__main__":
    b = chess.Board("4k3/1r5P/3p1p2/4pP2/1p2P2R/3P1K2/8/8 w - - 0 1")
    print(b, f"\nWhite's chance: {chance(brain(b, chess.WHITE)):.0f}")
    b = chess.Board("4k3/1r6/3p1p2/4pP2/1p2P2R/3P1K2/7P/8 w - - 0 1")
    print(f"With that pawn back home: {chance(brain(b, chess.WHITE)):.0f}\n")
    b = chess.Board("r1bqk1nr/pppp1ppp/2n5/2b1p3/2B1P3/5N2/PPPP1PPP/RNBQK2R w KQkq - 4 4")
    print(b)
    for name, player in (("only looks", only_looks), ("looks, and asks its question", looks_and_asks)):
        rookie4.looked_at = 0
        moves, score = player(b)
        print(f"  {name}: {', '.join(b.san(m) for m in moves)}  ({chance(score):.0f} out of 100, {rookie4.looked_at} boards)")
