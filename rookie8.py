"""Rookie Season, episode 8: the Rookie that taught itself.
Needs: pip install chess numpy, and self_taught.npz, from_nothing.npz, and episode 7's files
(rookie7.py, rookie5.py, rookie4.py, rookie2.py, pointer.npz, brain.npz) in the same folder"""
import chess
import numpy as np
import rookie5
import rookie7
from rookie7 import share

HEADS = {"its teacher": {**np.load("pointer.npz"), **np.load("brain.npz")},
         "itself":      dict(np.load("self_taught.npz"))}

def learned_from(who):
    """Same Rookie, same search. Only the learned numbers change."""
    n = HEADS[who]
    rookie7.W1, rookie7.B1, rookie7.W2, rookie7.B2 = n["w1"], n["b1"], n["w2"], n["b2"]
    rookie5.prices, rookie5.bias, rookie5.loud, rookie5.last = n["prices"], n["bias"], n["loud"], n["last"]

def show(board, looks=800, top=4):
    t = share(board, looks)
    for i in np.argsort(-t.tries, kind="stable")[:top]:
        print(f"    {board.san(t.moves[i]):6} liked {100 * t.liked[i]:4.1f}%   {int(t.tries[i]):4} looks   worth {50 + 50 * t.total[i] / max(1, t.tries[i]):3.0f}")
    return t

if __name__ == "__main__":
    print("THE LESSON. First instinct says knight f6. 800 looks later, it says pawn g6:")
    learned_from("its teacher")
    show(chess.Board("r1bqkbnr/pppp1ppp/2n5/4p2Q/2B1P3/8/PPPP1PPP/RNB1K1NR b KQkq - 3 3"))

    before = chess.Board("3q1r2/2pb1p1k/p1p2p2/2b1pN2/1r1pP3/1P1P1P2/P1P3PP/RN2QRK1 b - - 4 17")
    after = before.copy(); after.push_san("a5")
    print("\nPALAK'S GAME 1. The Rookie is Black:")
    print(before)
    for who in HEADS:
        learned_from(who)
        print(f"  It learned from {who}:")
        show(before)
        t = share(after, 800)
        i = [after.san(m) for m in t.moves].index("Qh4+")
        print(f"    and after pawn a5, her queen to h4 is number {i + 1} of {len(t.moves)} on its list, liked {100 * t.liked[i]:.1f}%. It gets {int(t.tries[i])} of 800 looks")

    print("\nFROM NOTHING. The starting board, but THEY have no queen. Our chance out of 100:")
    b = chess.Board(); b.remove_piece_at(chess.D8)
    z = np.load("from_nothing.npz")
    says = []
    for r in range(11):
        rookie5.prices, rookie5.bias, rookie5.loud, rookie5.last = z["prices"][r], z["bias"][r], z["loud"][r], z["last"][r]
        says.append(f"{rookie5.chance(rookie5.brain(b, chess.WHITE)):.0f}")
    print("  before any games:", says[0], "  after each round of 2,400 games:", " ".join(says[1:]))
