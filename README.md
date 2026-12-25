# Beat the Rookie

A chess bot that knows the rules and nothing else. For every move it could make, it finishes the game at random many times, counts the wins and losses, and plays the move with the best score.

From **Rookie Season, episode 1: Can luck play chess?** on [Slowly Brewed Tech](https://www.youtube.com/@SlowlyBrewedTech).

## Play it

Open `index.html` in any browser. It's one file, with nothing to install, and it works offline.

- **Just play:** choose 1, 10, 100 or 1,000 random games per move.
- **10-game challenge:** the Rookie gets more random games as you go. My score was 9 wins and 1 very embarrassing draw.

## Read the code

`rookie.py` is the short Python version from the video.

```
pip install chess
```

```python
import chess
from rookie import pick_move

board = chess.Board()
print(pick_move(board, games=10))
```

Python is slow here: about 0.01 seconds per random game. The page runs the same idea in faster code. It also calls a draw sooner, after 50 moves each without a capture or a pawn move.
