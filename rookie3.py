"""Rookie Season, episode 3: the Rookie that dreams.
Needs: pip install chess, and rookie2.py (episode 2) in the same folder"""
import heapq
import random
import chess
from rookie2 import worst_case

# ---------- 1. a planner for a city (this is A*) ----------
def find_road(start, goal, roads, guess):
    to_try = [(guess(start), 0, start)]
    steps_to = {start: 0}
    looked_at = 0
    while to_try:
        _, steps, here = heapq.heappop(to_try)          # the most promising corner
        if steps > steps_to[here]:
            continue
        looked_at += 1
        if here == goal:
            return steps, looked_at
        for corner in roads(here):
            if steps + 1 < steps_to.get(corner, 1e9):
                steps_to[corner] = steps + 1
                score = steps + 1 + guess(corner)       # steps so far + a guess of what's left
                heapq.heappush(to_try, (score, steps + 1, corner))

# ---------- 2. the dream ----------
def checkmate_in_one(board):
    for move in list(board.legal_moves):
        board.push(move)
        found = board.is_checkmate()
        board.pop()
        if found:
            return move

def dream(board, move):
    """After my move, is there ANY reply that lets me checkmate?"""
    board = board.copy()
    board.push(move)
    for reply in list(board.legal_moves):
        board.push(reply)
        if checkmate_in_one(board):
            return reply                                # the reply I'm hoping for
        board.pop()

def safest(board):
    """The moves with the best worst case."""
    score = {m: worst_case(board, m) for m in board.legal_moves}
    best = max(score.values())
    return [m for m in score if score[m] > best - 1e-6]

def pick(board, moves):
    random.shuffle(moves)
    for move in moves:
        if dream(board, move):
            return move

def dreamer(board):
    """Dream first. This is the one that kept losing."""
    return checkmate_in_one(board) or pick(board, list(board.legal_moves)) or random.choice(safest(board))

def careful(board):
    """Safe first, dream second."""
    moves = safest(board)
    return checkmate_in_one(board) or pick(board, moves) or random.choice(moves)

# ---------- 3. the two examples from the video ----------
# A = you, B = the station, # = closed
CITY = """
......##.#..........
..................#.
....##....##....#.#.
..#.............#...
.#.#........#.......
......#...##.#....#.
.............#..#.#.
..#..####...........
...#..............#.
..A#.#.........##B..
.....#.##..##.##..#.
......#....##.....#.
......#..#...#.#....
..#......#...#.#....
.#....#....#..#.....
.....###........#...
..............#..#..
.......#..#.#.#.....
.......#..........#.
..#..............##.
""".split()

def city_example():
    spots = {(x, y): c for y, row in enumerate(reversed(CITY)) for x, c in enumerate(row)}
    start = next(s for s in spots if spots[s] == "A")
    goal = next(s for s in spots if spots[s] == "B")

    def roads(here):
        x, y = here
        return [s for s in ((x+1, y), (x-1, y), (x, y+1), (x, y-1)) if spots.get(s, "#") != "#"]

    def straight_there(s):                              # as if nothing was closed
        return abs(s[0] - goal[0]) + abs(s[1] - goal[1])

    for name, guess in (("spread out evenly", lambda s: 0), ("lean towards it (A*)", straight_there)):
        steps, looked_at = find_road(start, goal, roads, guess)
        print(f"{name}: a road of {steps} blocks, {looked_at} corners checked")

def queen_example():
    board = chess.Board("rnbqkbnr/pp1p1p1p/2p3p1/4p3/2P5/1P2P1PP/P2P1P2/RNBQKBNR w KQkq - 0 6")
    print(board)
    moves = list(board.legal_moves)
    safe = safest(board)
    dreams = [board.san(m) for m in moves if dream(board, m)]
    print(len(moves), "moves,", len(moves) - len(safe), "could cost it something,", len(safe), "are safe")
    print("moves with a dream:", dreams)
    print("the dreamer plays", board.san(dreamer(board)))
    print("the careful one plays", board.san(careful(board)))

if __name__ == "__main__":
    city_example()
    print()
    queen_example()
