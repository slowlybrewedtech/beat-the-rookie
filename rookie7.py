"""Rookie Season, episode 7: the Rookie that points at moves, then shares out its looks.
Needs: pip install chess numpy, and pointer.npz, brain.npz, rookie5.py, rookie4.py and rookie2.py in the same folder"""
import math
import chess
import numpy as np
from rookie5 import inputs, brain

numbers = np.load("pointer.npz")
W1, B1 = numbers["w1"], numbers["b1"]        # 768 inputs x 128 neurons, and their biases
W2, B2 = numbers["w2"], numbers["b2"]        # one row for every "from this square, to that square"

def number_of(move, me):
    """Which output belongs to this move? Seen from the side of whoever is moving."""
    flip = 0 if me else 56
    return (move.from_square ^ flip) * 64 + (move.to_square ^ flip)

def softmax(scores):
    grown = np.exp(scores)
    return grown / grown.sum()

def pointer(board):
    """Every legal move, and how much the pointer likes it. Favourites first."""
    moves  = list(board.legal_moves)
    speaks = np.maximum(0, W1[inputs(board, board.turn)].sum(axis=0) + B1)
    rows   = [number_of(m, board.turn) for m in moves]
    scores = W2[rows] @ speaks + B2[rows]
    scores = scores - 9 * np.array([m.promotion not in (None, chess.QUEEN) for m in moves])
    order  = np.argsort(-scores, kind="stable")
    return [moves[i] for i in order], softmax(scores)[order]
# the -9: a pawn that gets to the end almost always wants to be a queen

class Place:
    """One board in the search: its moves, and what we know about each of them."""
    def __init__(self, board):
        self.moves, self.liked = pointer(board)
        self.tries = np.zeros(len(self.moves))
        self.total = np.zeros(len(self.moves))
        self.after = {}

def next_look(p):
    looks   = p.tries.sum()
    average = p.total.sum() / looks if looks else 0.2
    good    = np.where(p.tries > 0, p.total / np.maximum(p.tries, 1), average - 0.2)
    curious = 1.5 * p.liked * math.sqrt(looks + 1) / (1 + p.tries)
    return np.argmax(good + curious)
# the 1.5 and the 0.2 are numbers WE chose. A move nobody has tried starts a bit below average.

def one_look(p, board, deep=0):
    """Walk down the favourite path to a new board, ask the brain, and carry the answer back up."""
    if board.halfmove_clock >= 100 or deep > 60:
        return 0
    i = next_look(p)
    board.push(p.moves[i])
    if board.is_checkmate():
        mine = 1
    elif not any(board.legal_moves):
        mine = 0
    elif i not in p.after:
        p.after[i] = Place(board)
        mine = -(2 / (1 + math.exp(-brain(board, board.turn))) - 1)
    else:
        mine = -one_look(p.after[i], board, deep + 1)
    board.pop()
    p.tries[i] += 1
    p.total[i] += mine
    return mine
# +1 is a sure win for whoever moves, -1 is a sure loss

def share(board, looks=800):
    top = Place(board)
    for _ in range(looks):
        one_look(top, board)
    return top

def play(board, looks=800):
    top = share(board, looks)
    return top.moves[int(np.argmax(top.tries))]

if __name__ == "__main__":
    b = chess.Board("3k4/5R2/1pq1N1p1/p1p5/b1B5/8/1P6/4K3 b - - 7 1")
    print(b, "\nOnly three legal moves:")
    for m, k in zip(*pointer(b)):
        print(f"  {b.san(m):6} {100 * k:.0f}%")
    b = chess.Board("r1bqkbnr/pppp1ppp/2n5/4p2Q/2B1P3/8/PPPP1PPP/RNB1K1NR b KQkq - 3 3")
    p, n = share(b, 9), 10                    # nine looks are done, so who gets look number 10?
    print("\nThe four-move checkmate board. Who gets look number 10? (out of 100)")
    average = p.total.sum() / p.tries.sum()
    for name in ("Nf6", "g6"):
        i = [b.san(m) for m in p.moves].index(name)
        good = 50 + 50 * (p.total[i] / p.tries[i] if p.tries[i] else average - 0.2)
        curious = 75 * p.liked[i] * math.sqrt(n) / (1 + p.tries[i])
        print(f"  {name:4} good {good:.0f} + curious {curious:.0f} = {good + curious:.0f}")
    print("\nWatch it change its mind:")
    for n in (10, 20, 40, 100, 800):
        t = share(b, n)
        c = {b.san(m): int(k) for m, k in zip(t.moves, t.tries)}
        print(f"  {n:4} looks: Nf6 gets {c['Nf6']}, g6 gets {c['g6']}. It plays {b.san(t.moves[int(np.argmax(t.tries))])}")
    b = chess.Board("r2qkbnr/pp1np2p/2p3p1/3b1p2/3PN3/3N4/PPPBQPPP/R3KB1R w KQkq - 0 11")
    print("\nPalak's game 4. There's a checkmate here:")
    for n in (800, 2400):
        t = share(b, n)
        i = [b.san(m) for m in t.moves].index("Nd6#")
        print(f"  {n:4} looks: {int(t.tries[i])} of them at the checkmate (liked {100 * t.liked[i]:.1f}%). It plays {b.san(t.moves[int(np.argmax(t.tries))])}")
