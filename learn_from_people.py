"""Rookie Season, episode 9: teach a pointer to guess what a PERSON would play.
Needs: pip install numpy, and people_practice.npz in the same folder. Takes a few minutes.
It's episode 6's program, line for line. Only the lessons changed: the boards come from real
people's games, and PICK is the move the person played. Nobody checked if it was a good one.
The film's pointer practised on 1,084,097 moves. This file has about 200,000, so yours scores lower."""
import time
import numpy as np

D = np.load("people_practice.npz")
ON, LEGAL, PICK, EXAM = D["on"].astype(int), D["legal"].astype(int), D["pick"].astype(int), D["exam"]
# ON: which of the 768 inputs are on (768 = nothing). LEGAL: the legal moves (4096 = nothing).
# PICK: which of those the person played. EXAM: boards from games it never practises on.

rng = np.random.default_rng(1)
W1 = rng.normal(0, 0.05, (769, 128)); B1 = np.zeros(128)      # everything starts out random
W2 = rng.normal(0, 0.05, (4097, 128)); B2 = np.zeros(4097)
numbers = [W1, B1, W2, B2]
fast, slow = [np.zeros_like(n) for n in numbers], [np.zeros_like(n) for n in numbers]
step = 0

def look(on, legal):
    W1[768] = 0
    total  = W1[on].sum(axis=1) + B1
    speaks = np.maximum(0, total)
    scores = np.einsum("bmh,bh->bm", W2[legal], speaks) + B2[legal]
    scores[legal == 4096] = -1e9
    grown  = np.exp(scores - scores.max(axis=1, keepdims=True))
    return total, speaks, grown / grown.sum(axis=1, keepdims=True)

def practise(on, legal, pick):
    global step
    total, speaks, percent = look(on, legal)
    answer = np.zeros_like(percent)
    answer[np.arange(len(pick)), pick] = 1                    # 100% on the move the person played
    push = (percent - answer) / len(pick)                     # cross-entropy: how wrong was every move?
    # now hand the blame back, all the way to the first numbers
    blame = np.einsum("bm,bmh->bh", push, W2[legal]) * (total > 0)
    g = [np.zeros_like(n) for n in numbers]
    np.add.at(g[0], on, blame[:, None, :]);  g[1] = blame.sum(axis=0)
    np.add.at(g[2], legal, push[:, :, None] * speaks[:, None, :]);  np.add.at(g[3], legal, push)
    step += 1                                                 # Adam: gradient descent with a memory
    for n, d, f, s in zip(numbers, g, fast, slow):
        f *= 0.9;   f += 0.1 * d
        s *= 0.999; s += 0.001 * d * d
        n -= 0.0015 * (f / (1 - 0.9 ** step)) / (np.sqrt(s / (1 - 0.999 ** step)) + 1e-8)

def exam():
    test, first, five = np.flatnonzero(EXAM), 0, 0
    for i in range(0, len(test), 500):
        t = test[i:i + 500]
        percent = look(ON[t], LEGAL[t])[2]
        better = (percent > percent[np.arange(len(t)), PICK[t]][:, None]).sum(axis=1)
        first += (better < 1).sum();  five += (better < 5).sum()
    return 100 * first / len(test), 100 * five / len(test)

if __name__ == "__main__":
    t0 = time.time()
    print("before any practice: its favourite is the person's move %.0f%% of the time, top five %.0f%%" % exam())
    homework = np.flatnonzero(~EXAM)
    for lap in range(3):
        rng.shuffle(homework)
        for i in range(0, len(homework) - 255, 256):
            b = homework[i:i + 256]
            practise(ON[b], LEGAL[b], PICK[b])
        print(f"lap {lap + 1}: favourite %.0f%%, top five %.0f%%" % exam(), f"({time.time() - t0:.0f} s)")
    np.savez_compressed("my_people.npz", w1=W1[:768].astype("f4"), b1=B1.astype("f4"), w2=W2[:4096].astype("f4"), b2=B2[:4096].astype("f4"))
    print("saved my_people.npz. To play with it, rename it to people.npz and run rookie9.py")
