import random
import chess

def finish_at_random(board):
    while not board.is_game_over():
        move = random.choice(list(board.legal_moves))
        board.push(move)
    return board.result()

def score(board, move, games):
    me = "1-0" if board.turn == chess.WHITE else "0-1"
    total = 0
    for _ in range(games):
        copy = board.copy()
        copy.push(move)
        result = finish_at_random(copy)
        if result == me:
            total += 1
        elif result != "1/2-1/2":
            total -= 1
    return total / games

def pick_move(board, games):
    return max(board.legal_moves,
               key=lambda move: score(board, move, games))
