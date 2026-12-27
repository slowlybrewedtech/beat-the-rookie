# Beat the Rookie

A little chess bot that starts with the rules and nothing else, and gets smarter every episode. From **Rookie Season** on [Slowly Brewed Tech](https://www.youtube.com/@SlowlyBrewedTech).

## Play it

- **Round one, the Rookie that runs on luck:** https://slowlybrewedtech.github.io/beat-the-rookie/ (my score: 9 wins and 1 very embarrassing draw)
- **Round two, the Rookie that knows its prices:** https://slowlybrewedtech.github.io/beat-the-rookie/round-two.html (my score: 3 wins, 1 draw, 1 loss)
- **Round three, the Rookie that dreams of checkmate:** https://slowlybrewedtech.github.io/beat-the-rookie/round-three.html (my score: 4 wins, 1 loss)
- **Round four, the Rookie that keeps asking:** https://slowlybrewedtech.github.io/beat-the-rookie/round-four.html (my score: 2 wins, 1 draw, 2 losses)

Each one is a single file with nothing to install. Download it and it works offline too.

## Episode 4: what if it never stops asking?

```
pip install chess
python3 rookie4.py
```

It takes a few seconds, and it shows the two boards from the video:

- **The knight it gives away.** The Rookie that asks once has one favourite move, and it's knight takes pawn. The one that finishes the fight has 24 favourites, and that isn't one of them.
- **Turing's last move, 1952.** The one that finishes the fight picks queen takes pawn (Qxd6), the same move that lost Turing's side its queen.

`rookie4.py` needs `rookie2.py` in the same folder. It has three players: `asks_once`, `asks_once_then_fights` and `asks_twice`. The skipping from the video (alpha-beta pruning) is the `if best >= enough` line. `asks_twice` is slow in Python, so give it time. The page runs the same idea in faster code.

In round four you play five games: three against the one that asks once and finishes the fight, and two against the one that asks twice, in a random order. You find out which was which after each game.

## Episode 3: look all the way to checkmate?

```
pip install chess
python3 rookie3.py
```

It runs the two examples from the video:

- **The city.** Spreading out evenly checks 240 corners. Leaning towards the station (A*) checks 38, and the road is just as short.
- **The queen next to the pawn.** The dreamer plays it, because one reply out of 32 would let it checkmate. The careful one asks its old question first, so it never gets that far.

`rookie3.py` needs `rookie2.py` in the same folder. It has two players: `dreamer` picks any move with a dream, and `careful` only dreams between moves that are already safe. Python is slow at this, so a move can take a while when there are lots of pieces around. The page runs the same idea in faster code.

In round three you play five games: three against the dreamer and two against the careful one, in a random order. You find out which was which after each game.

## Episode 2: what is a queen worth?

**Learn the prices** (no extra packages needed, takes a few seconds):

```
python3 learn_prices.py
```

It looks at 300,000 photos from 30,000 random games, and nudges its prices after each one. With a pawn as 1, the queen comes out at about 4.6.

```
python3 learn_prices.py photos_rookie.csv
```

Same code, but learning from the new Rookie's own games. Now the queen is about 12.3.

```
pip install chess
python3 learn_prices.py play 3000
```

This plays new random games first, then learns from them (about a minute). With so few games the prices jump around from run to run, so try more if you have time.

**The new Rookie** is in `rookie2.py`. Before each move it asks: what's the worst you could do to me? Run it to see the two-pawns board from the video.

A photo is one row: how many extra pieces White has (a minus means Black has them), and whether White won. Photos are never taken in the middle of a trade.

## Episode 1: can luck play chess?

`rookie.py` finishes the game at random many times for every move it could make, counts the wins and losses, and plays the move with the best score.

```python
import chess
from rookie import pick_move

board = chess.Board()
print(pick_move(board, games=10))
```

Python is slow here: about 0.01 seconds per random game. The page runs the same idea in faster code. It also calls a draw sooner, after 50 moves each without a capture or a pawn move.
