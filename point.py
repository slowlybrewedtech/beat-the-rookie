"""Rookie Season, episode 6: the network that points at moves.
Needs: pip install chess numpy, and pointer.npz in the same folder.
  python3 point.py                        the boards from the video
  python3 point.py my_pointer.npz         the same boards, with the pointer you trained yourself
  python3 point.py "a board as a FEN"     any board you like"""
import sys
import chess
import numpy as np

file = next((a for a in sys.argv[1:] if a.endswith(".npz")), "pointer.npz")
numbers = np.load(file)
W1, B1 = numbers["w1"], numbers["b1"]        # 768 switches x 128 neurons, and a starting number for each neuron
W2, B2 = numbers["w2"], numbers["b2"]        # one row for every "from this square, to that square"

def switches(board):
    """Which of the 768 switches are on? Our pieces first, then theirs. "Ours" is whoever is moving."""
    on = []
    for square, piece in board.piece_map().items():
        kind = piece.piece_type - 1 + (0 if piece.color == board.turn else 6)
        on.append(kind * 64 + (square if board.turn else square ^ 56))
    return on

def number_of(move, me):
    """Which of the 4,096 scores belongs to this move?"""
    flip = 0 if me else 56
    return (move.from_square ^ flip) * 64 + (move.to_square ^ flip)

def softmax(scores):
    bars = np.exp(scores)                    # e to the power of every score: never below zero
    return bars / bars.sum()                 # then share out 100%

def point(board):
    """Every move the rules allow, with its score and how much the pointer likes it. Favourites first."""
    moves  = list(board.legal_moves)
    speaks = np.maximum(0, W1[switches(board)].sum(axis=0) + B1)        # the 128 neurons
    rows   = [number_of(m, board.turn) for m in moves]                  # only read the scores we need
    scores = W2[rows] @ speaks + B2[rows]                               # the neurons vote
    scores = scores - 9 * np.array([m.promotion not in (None, chess.QUEEN) for m in moves])
    return sorted(zip(moves, scores, softmax(scores)), key=lambda x: -x[1])
# the -9: a pawn that gets to the end almost always wants to be a queen

def show(title, fen, how_many=5):
    board = chess.Board(fen)
    found = point(board)
    print(f"\n{title}\n{board}\n{'White' if board.turn else 'Black'} to move, {len(found)} moves:")
    for move, score, liked in found[:how_many]:
        print(f"  {board.san(move):6} score {score:5.2f}   {100 * liked:3.0f}%")

if __name__ == "__main__":
    mine = [a for a in sys.argv[1:] if not a.endswith(".npz")]
    if mine:
        show("Your board", " ".join(mine))
    else:
        show("Three moves to share 100% between", "3k4/5R2/1pq1N1p1/p1p5/b1B5/8/1P6/4K3 b - - 7 1")
        show("The board where you had a go", "r1bqkbnr/pppp1ppp/2n5/4p2Q/2B1P3/8/PPPP1PPP/RNB1K1NR b KQkq - 3 3")
        show("The game it lost: its five favourites", "3r1rk1/4Qppp/2b3q1/p1p5/2N5/2P5/PP1P1PP1/R1B2RK1 w - - 3 1")
