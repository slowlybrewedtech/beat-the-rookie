"""Rookie Season, episode 10: the same Rookie, the same lessons, better eyes.
Needs: pip install chess numpy, and better_eyes.npz, people.npz and episode 9's files
(rookie9.py, rookie7.py, rookie5.py, rookie4.py, rookie2.py, pointer.npz, brain.npz) in the same folder"""
import chess
import numpy as np
import rookie7
from rookie5 import inputs
from rookie7 import number_of, softmax

eyes = dict(np.load("better_eyes.npz"))
old_pointer = rookie7.pointer

def see(board):
    """Everything the network is told about the board."""
    me = board.turn
    flip = 0 if me else 56
    seen = list(inputs(board, me))                        # the old eyes: who stands where
    for square, piece in board.piece_map().items():
        attacked = board.is_attacked_by(not piece.color, square)
        guarded  = board.is_attacked_by(piece.color, square)
        kind = (piece.piece_type - 1) + (0 if piece.color == me else 6)
        seen.append(768 + 768 * (2 * attacked + guarded) + 64 * kind + (square ^ flip))
    if board.move_stack:
        seen.append(3840 + (board.peek().to_square ^ flip))    # where the last move landed
    return seen

def about(board, move):
    """What this move does: who moves, what it takes, is the new square attacked, is it guarded, is it check?"""
    me, piece = board.turn, board.piece_type_at(move.from_square)
    takes = 1 if board.is_en_passant(move) else board.piece_type_at(move.to_square) or 0
    lifted = board.copy(stack=False)
    lifted.remove_piece_at(move.from_square)
    attacked = lifted.is_attacked_by(not me, move.to_square)
    guarded  = lifted.is_attacked_by(me, move.to_square)
    return 4 * (7 * (piece - 1) + takes) + 2 * attacked + guarded, 336 + board.gives_check(move)

def pointer(board):
    moves  = list(board.legal_moves)
    speaks = np.maximum(0, eyes["w1"][see(board)].sum(axis=0) + eyes["b1"])
    rows   = [number_of(m, board.turn) for m in moves]
    does   = np.array([about(board, m) for m in moves])
    votes  = eyes["w2"][rows] + eyes["w3"][does].sum(axis=1)
    scores = votes @ speaks + eyes["b2"][rows] + eyes["b3"][does].sum(axis=1)
    scores = scores - 9 * np.array([m.promotion not in (None, chess.QUEEN) for m in moves])
    order  = np.argsort(-scores, kind="stable")
    return [moves[i] for i in order], softmax(scores - scores.max())[order]

def better_eyes():
    rookie7.pointer = pointer

def old_eyes():
    n = np.load("people.npz")
    rookie7.W1, rookie7.B1, rookie7.W2, rookie7.B2 = n["w1"], n["b1"], n["w2"], n["b2"]
    rookie7.pointer = old_pointer

if __name__ == "__main__":
    games = {
        "Episode 5, game 2. White's queen has just landed on g7":
            "Nc3 c6 Nf3 e5 Nxe5 d6 Nxf7 Kxf7 d4 Ke8 Bd2 Nf6 Nd5 Nxd5 e4 Ne7 Bc4 d5 exd5 Nxd5 Bxd5 cxd5 O-O Be7 a4 Nd7 b4 Nf6 b5 Ne4 b6 Nxd2 Qxd2 a6 Rad1 Bd7 Qh6 Bf8 Qxg7",
        "Episode 3, game 2. White's king has just stepped up to Black's rook":
            "Na3 d5 f3 Nf6 c3 e5 Nb1 Bc5 Qa4+ Qd7 Qxd7+ Bxd7 d4 exd4 cxd4 Bxd4 e3 Bc5 h3 O-O Rh2 Re8 a3 Bxe3 Bxe3 Rxe3+ Kf2",
        "Episode 9, game 2. Move ten":
            "e4 e5 Nf3 Nc6 Bc4 a6 Nc3 b5 Bb3 b4 Nd5 Bd6 d4 Nxd4 Nxd4 exd4 Qxd4 Bb7 Qxg7"}
    for name, moves in games.items():
        board = chess.Board()
        for m in moves.split():
            board.push_san(m)
        print(f"\n{name}. Palak is Black, and it's her move")
        for who, wear in (("old eyes", old_eyes), ("better eyes", better_eyes)):
            wear()
            m, liked = rookie7.pointer(board)
            print(f"  {who:11} one glance: {board.san(m[0]):5} ({100 * liked[0]:.0f}%)   800 looks: {board.san(rookie7.play(board))}")
            board.push(m[0])
            mates = [board.san(r) for r in board.legal_moves if board.san(r).endswith("#")]
            if mates:
                print(f"              and then White plays {mates[0]}, checkmate")
            board.pop()
