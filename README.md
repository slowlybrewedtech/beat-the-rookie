# Beat the Rookie

A little chess bot that starts with the rules and nothing else, and gets smarter every episode. From **Rookie Season** on [Slowly Brewed Tech](https://www.youtube.com/@SlowlyBrewedTech).

## Play it

- **Round one, the Rookie that runs on luck:** https://slowlybrewedtech.github.io/beat-the-rookie/ (my score: 9 wins and 1 very embarrassing draw)
- **Round two, the Rookie that knows its prices:** https://slowlybrewedtech.github.io/beat-the-rookie/round-two.html (my score: 3 wins, 1 draw, 1 loss)
- **Round three, the Rookie that dreams of checkmate:** https://slowlybrewedtech.github.io/beat-the-rookie/round-three.html (my score: 4 wins, 1 loss)
- **Round four, the Rookie that keeps asking:** https://slowlybrewedtech.github.io/beat-the-rookie/round-four.html (my score: 2 wins, 1 draw, 2 losses)
- **Round five, the Rookie with a brain:** https://slowlybrewedtech.github.io/beat-the-rookie/round-five.html (my score: 1 win, 1 draw, 3 losses)
- **Round seven, the Rookie that points and shares out its looks:** https://slowlybrewedtech.github.io/beat-the-rookie/round-seven.html (my score: 1 draw, 4 losses. Ouch.)
- **Round eight, the Rookie that taught itself:** https://slowlybrewedtech.github.io/beat-the-rookie/round-eight.html (my score: 1 win, 4 losses)
- **Round nine, the Rookie that learned from people:** https://slowlybrewedtech.github.io/beat-the-rookie/round-nine.html (my score: 1 draw, 4 losses. And it guessed 56 of my 143 moves.)
- **Round ten, the Rookie with better eyes:** https://slowlybrewedtech.github.io/beat-the-rookie/round-ten.html (my score: 1 win, 4 losses. But the win was against the one with better eyes!)

Each one is a single file with nothing to install. Download it and it works offline too.

## Episode 10: what if it had better eyes?

**See the boards from the video** (takes a few seconds):

```
pip install chess numpy
python3 rookie10.py
```

- **The free queen.** One glance with the old eyes takes a pawn. With better eyes it takes the queen, and it's more than 99% sure.
- **The rook nobody guards.** The old eyes bring out a knight and leave it there. The better eyes move it to safety.
- **Move ten.** The old eyes say knight f6. The better eyes say knight e7... and then White's knight goes to f6, and that's checkmate. With 800 looks it plays queen h4 instead.

`rookie10.py` needs `better_eyes.npz`, `people.npz`, `pointer.npz`, `brain.npz`, `rookie9.py`, `rookie7.py`, `rookie5.py`, `rookie4.py` and `rookie2.py` in the same folder.

The new eyes are two functions. `see` is what it's told about the board: who stands where, which pieces are attacked, which are guarded, and where the last move landed. `about` is what it's told about a move: what moves, what it takes, whether the new square is attacked or guarded, and whether it's check. These extra clues are called features. Nobody tells it that being attacked is bad.

In round ten you play five games: three against the one with better eyes, and two against the one with the old eyes, in a random order. Both guess every move of yours before you play it. After each game you find out which Rookie it was, and how many of your moves each one guessed.

## Episode 9: what if it learned from us?

**See the boards from the video** (takes a few seconds):

```
pip install chess numpy
python3 rookie9.py
```

- **Seven knights.** My game, move by move: what it thought I'd play, and what I played. It says knight f6 seven times.
- **Everybody castles.** One glance says castle. After 800 looks it says bishop d4, which is what I played.
- **Grab it!** The pawn it's 93% sure a person would take, just before the other pawn becomes a queen.

`rookie9.py` needs `people.npz`, `pointer.npz`, `brain.npz`, `rookie7.py`, `rookie5.py`, `rookie4.py` and `rookie2.py` in the same folder. Only the pointer learned from people. The brain that says who's winning is still the one from episode 5.

**Teach your own** (about three minutes):

```
python3 learn_from_people.py
```

It starts from random numbers and practises on moves that real people played. Before any practice it guesses the person's move 5% of the time, and after three laps about 28%. The one in the video gets 34%, because it practised on more than a million moves and `people_practice.npz` has about 200,000. The boards come from public Lichess games, and there are no names in the file.

In round nine you play five games: three against the one that learned from people, and two against the one that taught itself, in a random order. Before every move of yours, it also guesses what you'll play. After each game you find out which Rookie it was, and how many of your moves it guessed.

## Episode 8: what if it taught itself?

**See the boards from the video** (takes a few seconds):

```
pip install chess numpy
python3 rookie8.py
```

- **The lesson.** First instinct likes the knight. After 800 looks it plays the pawn instead: 664 looks for the pawn, 34 for the knight.
- **The game I won.** After its pawn move, my queen move is number 10 on its list, and it gets 4 of the 800 looks.
- **Starting from nothing.** They have no queen, and before any games it gives itself 49 out of 100. After ten rounds against itself: 87.

`rookie8.py` needs `self_taught.npz`, `from_nothing.npz`, `pointer.npz`, `brain.npz`, `rookie7.py`, `rookie5.py`, `rookie4.py` and `rookie2.py` in the same folder.

**Watch one teach itself, from random numbers** (a minute or two):

```
python3 teach_itself.py
```

It plays 60 games against itself, keeps every board as a lesson, and learns once. That's far too few games to get good, so the answers barely move, and most of that is luck. Try more games: `python3 teach_itself.py 300 50` is 300 games with 50 looks a move. The random turn from the video is the `random_turn` function.

**The fast program:** `self_play.c` made the thousands of games in the video. The commands are at the top of the file, and you need a C compiler like gcc.

In round eight you play five games: three against the one that taught itself, and two against the one that stopped at its teacher, in a random order. You find out which was which after each game.

## Episode 7: why did it lose?

```
pip install chess numpy
python3 rookie7.py
```

It takes a few seconds, and it shows the boards from the video:

- **Who gets look number 10?** The knight: good 60 + curious 12 = 72. The pawn: good 49 + curious 25 = 74. The pawn gets it.
- **Watch it change its mind.** After 20 looks it still wants the knight, and that move loses to a checkmate. After 800 looks the pawn has 664 of them and the knight has 34.
- **The checkmate it never looked at.** With 800 looks, not one goes to it. With 2,400, it finds it.

`rookie7.py` needs `pointer.npz`, `brain.npz`, `rookie5.py`, `rookie4.py` and `rookie2.py` in the same folder. The curiosity sum is the `curious = ` line in `next_look`. There it runs from -1 to +1, so the 75 from the video's description is 1.5 here. Change it and see what happens: bigger explores more, smaller sticks to its favourites.

In round seven you play five games. One Rookie only ever looks at its five favourites. The other gets 800 looks to share out, and no move is banned. You find out which one you played after each game.

## Episode 6: which moves are worth a look?

**See what the pointer likes** (takes a second):

```
pip install chess numpy
python3 point.py
```

It shows the boards from the video, with the score and the share of 100% for its favourite moves. `point.py` needs `pointer.npz` in the same folder: that's the network from the video, 128 neurons. Give it any board you like:

```
python3 point.py "r1bqkbnr/pppp1ppp/2n5/4p3/4P3/5N2/PPPP1PPP/RNBQKB1R w KQkq - 2 3"
```

**Train your own** (a few minutes):

```
pip install numpy
python3 train_pointer.py
python3 point.py my_pointer.npz
```

It practises on the boards in `practice.npz` by copying what its teacher played, and takes an exam after every lap. In our test the teacher's move was in its top five 29% of the time before any practice, and 64% after three laps. The one in the video gets 78%, because it practised on 3.4 million boards and this file has 200,000. The push from the video, what it said minus what it should've said, is the `push = ` line.

Why the Rookie that only looks at its five favourites lost: that's episode 7, above.

## Episode 5: can it just look, and know?

```
pip install chess numpy
python3 rookie5.py
```

It takes a few seconds, and it shows the boards from the video:

- **The pawn one step from the end.** Both sides own the same pieces, so counting says it's a draw. The brain gives White 70 out of 100. Put that one pawn back home and it says 52.
- **The knight it gives away.** Only looking, it takes the pawn (Nxe5) and loses the knight. With its question back, it brings out the other knight instead (Nc3).

`rookie5.py` needs `brain.npz`, `rookie4.py` and `rookie2.py` in the same folder. `brain.npz` is the whole brain: 8 neurons, 6,161 numbers. Four sets of numbers are inside: `prices` (768 for each neuron, one for every kind of piece on every square), `bias`, `loud` (how loud each neuron's vote is) and `last`.

It learned from 64,600 games the episode 4 Rookie played against itself, more than 11 million boards, 6 times through. The learning ran in a faster program (C), so it isn't in this file. The brain in `brain.npz` is the exact one from the video.

It has two players: `only_looks` tries each move and takes the board it likes best, and `looks_and_asks` also checks what you could do back.

In round five you play five games: three against the one that looks and asks, and two against the one that only looks, in a random order. After each game you find out which was which, and you see what it thought its chances were after every move.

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
