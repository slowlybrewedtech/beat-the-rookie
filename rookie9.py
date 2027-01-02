"""Rookie Season, episode 9: the Rookie that learned from people.
Needs: pip install chess numpy, and people.npz and episode 7's files
(rookie7.py, rookie5.py, rookie4.py, rookie2.py, pointer.npz, brain.npz) in the same folder"""
import chess
import numpy as np
import rookie7

def learned_from(file):
    """Same Rookie, same search. Only the pointer's numbers change."""
    n = np.load(file)
    rookie7.W1, rookie7.B1, rookie7.W2, rookie7.B2 = n["w1"], n["b1"], n["w2"], n["b2"]

def glance(board):
    """What would a person play here? One look, no thinking."""
    moves, liked = rookie7.pointer(board)
    return moves[0], liked[0]

def think(board, looks=800):
    """The same question, but it can try a move out before it answers."""
    return rookie7.play(board, looks)

if __name__ == "__main__":
    learned_from("people.npz")
    game = "e4 e5 Nf3 Nc6 Bc4 a6 Nc3 b5 Bb3 b4 Nd5 Bd6 d4 Nxd4 Nxd4 exd4 Qxd4 Bb7 Qxg7 Bxd5 Bxd5 Ke7 Qxf7#"
    b, knight = chess.Board(), 0
    print("Palak is Black. What does one glance think she'll play?")
    for played in game.split():
        if b.turn == chess.BLACK:
            m, liked = glance(b)
            knight += b.san(m) == "Nf6"
            line = f"  move {b.fullmove_number:2}: it says {b.san(m):4} ({100 * liked:2.0f}%), she played {played:5}"
            if b.fullmove_number >= 9:
                line += f" | after 800 looks it says {b.san(think(b))}"
            print(line)
        b.push_san(played)
    print(f"  It said knight f6 {knight} times.")
    b = chess.Board("rnb1k1nr/p6p/1p4p1/8/8/2P1BN2/Pq2BPPP/3RK2R w K - 0 18")
    m, liked = glance(b)
    print(f"\nPalak is White. One glance says {b.san(m)} ({100 * liked:.0f}%). She played Bd4.")
    t = rookie7.share(b, 800)
    for name in ("O-O", "Bd4"):
        i = [b.san(m) for m in t.moves].index(name)
        print(f"  {name:4} gets {int(t.tries[i]):3} of 800 looks, worth {50 + 50 * t.total[i] / t.tries[i]:.0f} out of 100 for White")
    b = chess.Board("2rk1b1r/2p5/p1B3Pp/8/3pN1Q1/8/PPPP2PP/R1B1K1NR w KQ - 0 15")
    print(f"\nPalak is White, and queen d7 is checkmate. One glance says {b.san(glance(b)[0])}.")
    b = chess.Board("8/5K2/1p1p3p/2b1p1kP/2P5/3P1p2/4Bp2/8 w - - 0 44")
    print(f"\nPalak is White. One glance says {b.san(glance(b)[0])} ({100 * glance(b)[1]:.0f}%). Then the pawn becomes a queen.")
