"""Rookie Season, episode 8: teach itself, from nothing.
python teach_itself.py            one small round: 60 games, 50 looks a move. A minute or two.
The film's Rookies did the same thing with a much faster program (self_play.c) and thousands of games.
Needs: pip install chess numpy, and rookie7.py, rookie5.py, rookie4.py, rookie2.py, pointer.npz, brain.npz"""
import sys
import chess
import numpy as np
import rookie5
import rookie7
from rookie5 import inputs
from rookie7 import Place, one_look, number_of, softmax

rng = np.random.default_rng(8)
GAMES, LOOKS = (int(x) for x in (sys.argv[1:3] + ["60", "50"][len(sys.argv) - 1:]))

# ---- a Rookie that knows nothing: every number is random
def nothing():
    rookie7.W1 = rng.uniform(-.1, .1, (768, 128)); rookie7.B1 = np.full(128, .1)
    rookie7.W2 = rng.uniform(-.05, .05, (4096, 128)); rookie7.B2 = np.zeros(4096)
    rookie5.prices = rng.uniform(-.08, .08, (768, 8)); rookie5.bias = np.full(8, .1)
    rookie5.loud = rng.uniform(-.15, .15, 8); rookie5.last = 0.0

# ---- the random turn: mix a quarter of pure chance into the first move
def random_turn(place):
    chance = rng.dirichlet([0.3] * len(place.moves))
    place.liked = 0.75 * place.liked + 0.25 * chance

# ---- one game against itself. Every board becomes a lesson
def play_itself(looks):
    board, lessons = chess.Board(), []
    while not board.is_game_over(claim_draw=True) and board.ply() < 200:
        place = Place(board)
        random_turn(place)
        for _ in range(looks):
            one_look(place, board)
        shares = place.tries / place.tries.sum()
        lessons.append((inputs(board, board.turn), [number_of(m, board.turn) for m in place.moves], shares, board.turn))
        board.push(place.moves[rng.choice(len(shares), p=shares) if board.ply() < 30 else np.argmax(shares)])
    end = board.outcome(claim_draw=True)
    winner = end.winner if end else None
    return [(on, rows, shares, 0.5 if winner is None else float(winner == me)) for on, rows, shares, me in lessons]

# ---- learn: nudge both networks towards the lesson
def learn(lessons, rounds=6, step=0.02):
    for _ in range(rounds):
        for k in rng.permutation(len(lessons)):
            on, rows, shares, won = lessons[k]
            # the pointer: what I said, minus how I really shared my looks
            hears = rookie7.W1[on].sum(axis=0) + rookie7.B1
            speaks = np.maximum(0, hears)
            push = softmax(rookie7.W2[rows] @ speaks + rookie7.B2[rows]) - shares
            back = (push @ rookie7.W2[rows]) * (hears > 0)
            np.subtract.at(rookie7.W2, rows, step * np.outer(push, speaks))
            np.subtract.at(rookie7.B2, rows, step * push)
            rookie7.W1[on] -= step * back; rookie7.B1 -= step * back
            # the judge: who I said would win, minus who really won
            hears = rookie5.prices[on].sum(axis=0) + rookie5.bias
            speaks = np.maximum(0, hears)
            push = 1 / (1 + np.exp(-(speaks @ rookie5.loud + rookie5.last))) - won
            back = push * rookie5.loud * (hears > 0)
            rookie5.loud -= step * push * speaks; rookie5.last -= step * push
            rookie5.prices[on] -= step * back; rookie5.bias -= step * back

def without(square):
    b = chess.Board(); b.remove_piece_at(square)
    return rookie5.chance(rookie5.brain(b, chess.WHITE))

if __name__ == "__main__":
    nothing()
    print(f"Before any games. THEY have no queen, and our chance is {without(chess.D8):.0f} out of 100")
    lessons = []
    for g in range(GAMES):
        lessons += play_itself(LOOKS)
        print(f"\r{g + 1} games, {len(lessons)} lessons", end="", flush=True)
    learn(lessons)
    print(f"\nAfter. THEY have no queen: {without(chess.D8):.0f}   no rook: {without(chess.A8):.0f}   no pawn: {without(chess.E7):.0f}")
    print("A small round is mostly luck. Run it again with more games and see.")
