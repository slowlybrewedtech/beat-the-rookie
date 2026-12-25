"""Rookie Season, episode 2: work out what each chess piece is worth, just from watching games.

    python3 learn_prices.py                      learn from 30,000 random games (about 10 seconds)
    python3 learn_prices.py photos_rookie.csv    learn from the new Rookie's own games
    python3 learn_prices.py play 3000            play new random games first, then learn from them
                                                 (this one needs: pip install chess)
"""
import csv, math, random, sys

PIECES = ["pawn", "knight", "bishop", "rook", "queen"]
price = {p: 0.0 for p in PIECES}          # every price starts at zero


# ---- the two pieces of code from the video

def chance_of_winning(extra):
    lead = sum(price[p] * extra[p]
               for p in price)
    return 1 / (1 + math.exp(-lead))

def learn(extra, won):
    surprise = won - chance_of_winning(extra)
    for p in price:
        price[p] += 0.001 * surprise * extra[p]


# ---- the photos: how many extra pieces White has (minus means Black has them), and who won

def read_photos(name):
    with open(name) as f:
        return [({p: int(row[p]) for p in PIECES}, int(row["white_won"]))
                for row in csv.DictReader(f)]

def play_random_games(games):
    import chess
    photos, decided = [], 0
    for _ in range(games):
        board, album = chess.Board(), []
        while not board.is_game_over():
            move = random.choice(list(board.legal_moves))
            quiet = not board.is_capture(move)
            board.push(move)
            if quiet and not board.is_check():
                album.append({name: len(board.pieces(kind, chess.WHITE)) - len(board.pieces(kind, chess.BLACK))
                              for kind, name in enumerate(PIECES, start=1)})
        if board.result() != "1/2-1/2":   # keep only the games somebody won
            decided += 1
            won = 1 if board.result() == "1-0" else 0
            photos += [(extra, won) for extra in random.sample(album, min(10, len(album)))]
    print(f"{games:,} random games played, {decided:,} of them had a winner")
    return photos


def main():
    args = sys.argv[1:]
    if args and args[0] == "play":
        photos = play_random_games(int(args[1]) if len(args) > 1 else 3000)
    else:
        photos = read_photos(args[0] if args else "photos_random.csv")
    print(f"Learning from {len(photos):,} photos")

    # Look at every photo several times. The prices wobble a little with every nudge,
    # so the answer is the average over the second half.
    rounds = max(6, 1_500_000 // len(photos))
    total = {p: 0.0 for p in PIECES}
    for r in range(rounds):
        random.shuffle(photos)
        for extra, won in photos:
            learn(extra, won)
            if r >= rounds // 2:
                for p in PIECES:
                    total[p] += price[p]

    print("If a pawn is worth 1:")
    for p in PIECES:
        print(f"  {p:<7}{total[p] / total['pawn']:6.2f}")

if __name__ == "__main__":
    main()
