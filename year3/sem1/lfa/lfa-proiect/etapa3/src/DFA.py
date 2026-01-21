from collections.abc import Callable
from dataclasses import dataclass
from itertools import product
# import pandas as pd
from typing import TypeVar
from functools import reduce

STATE = TypeVar('STATE')

@dataclass
class DFA[STATE]:
    S: set[str]
    K: set[STATE]
    q0: STATE
    d: dict[tuple[STATE, str], STATE]
    F: set[STATE]
    curr_state: STATE = None

    def accept(self, word: str) -> bool:
        # simulate the dfa on the given word. return true if the dfa accepts the word, false otherwise
        curr_state = self.q0
        for chr in word:
            if (curr_state, chr) in self.d:
                curr_state = self.d[curr_state, chr]
            else:
                return False
        if curr_state in self.F:
            return True
        else:
            return False
        
    def reset(self):
        self.curr_state = self.q0

    def update(self, chr):
        if (self.curr_state, chr) in self.d:
            self.curr_state = self.d[self.curr_state, chr]
        else:
            return False
        if 'synk' in str(self.curr_state):
            return False
        elif self.curr_state in self.F:
            return True
        return None

    def remap_states[OTHER_STATE](self, f: Callable[[STATE], 'OTHER_STATE']) -> 'DFA[OTHER_STATE]':
        # optional, but might be useful for subset construction and the lexer to avoid state name conflicts.
        # this method generates a new dfa, with renamed state labels, while keeping the overall structure of the
        # automaton.

        # for example, given this dfa:

        # > (0) -a,b-> (1) ----a----> ((2))
        #               \-b-> (3) <-a,b-/
        #                   /     ⬉
        #                   \-a,b-/

        # applying the x -> x+2 function would create the following dfa:

        # > (2) -a,b-> (3) ----a----> ((4))
        #               \-b-> (5) <-a,b-/
        #                   /     ⬉
        #                   \-a,b-/

        new_q0 = f(self.q0)
        new_K = set(map(f, self.K))
        new_d = {(f(k), t): f(v) for (k, t), v in self.d.items()}
        new_F = set(map(f, self.F))
        return DFA(self.S, new_K, new_q0, new_d, new_F)

    # hopcroft algorithm
    def minimize(self) -> 'DFA[STATE]':
        P = []
        if self.K - self.F:
            P += [self.K - self.F]
        if self.F:
            P += [self.F]
        W = P.copy()
        while W:
            A = W.pop()
            for t in self.S:
                X = {k for (k, t1), v in self.d.items() if t1 == t and v in A}
                for Y in P.copy():
                    intersection = X & Y
                    difference = Y - X
                    if intersection and difference:
                        P = [val for val in P if val != Y]
                        P += [intersection, difference]
                        if Y in W:
                            W = [val for val in W if val != Y]
                            W += [intersection, difference]
                        else:
                            if len(intersection) <= len(difference):
                                W += [intersection]
                            else:
                                W += [difference]
        # create new DFA from P
        K = set(map(frozenset, P))
        q0 = next(iter(K))
        for state in P:
            if self.q0 in state:
                q0 = frozenset(state)
                break
        F = {frozenset(state) for state in P if self.F & state}
        d = dict()
        for state in K:
            for t in self.S:
                st = next(iter(state))
                if (st, t) in self.d:
                    for state1 in K:
                        if self.d[st, t] in state1:
                            d[state, t] = state1
                            break
        return DFA(self.S, K, q0, d, F)
