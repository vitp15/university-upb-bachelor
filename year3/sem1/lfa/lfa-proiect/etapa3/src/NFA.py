from .DFA import DFA

from dataclasses import dataclass
from collections.abc import Callable

EPSILON = ''  # this is how epsilon is represented by the checker in the transition function of NFAs
SYNK = "synk"

@dataclass
class NFA[STATE]:
    S: set[str]
    K: set[STATE]
    q0: STATE
    d: dict[tuple[STATE, str], set[STATE]]
    F: set[STATE]

    def epsilon_closure(self, state: STATE) -> set[STATE]:
        # compute the epsilon closure of a state (you will need this for subset construction)
        # see the EPSILON definition at the top of this file
        s = {state}
        checked = set()
        to_check = {state}
        while bool(to_check):
            st = next(iter(to_check))
            if not st in checked and (st, EPSILON) in self.d:
                s |= self.d[st, EPSILON]
                to_check |= self.d[st, EPSILON]
                checked.add(st)
            if st in to_check:
                to_check.remove(st)
        return s

    def subset_construction(self) -> DFA[frozenset[STATE]]:  
        # convert this nfa to a dfa using the subset construction algorithm
        new_q0 = self.epsilon_closure(self.q0)
        to_check = {frozenset(new_q0)}
        checked = set()
        new_K = {frozenset(new_q0)}
        new_d = dict()
        new_F = set()
        if self.F != self.F.difference(new_q0):
            new_F.add(frozenset(new_q0))
        while bool(to_check):
            states = next(iter(to_check))
            if not states in checked:
                for t in self.S:
                    if t == EPSILON:
                        continue
                    new_state = set()
                    for st in states:
                        if (st, t) in self.d:
                            states_from_st = set()
                            states_from_st |= self.d[st, t]
                            epsilon_reacheable_states = set()
                            for new_st in states_from_st:
                                epsilon_reacheable_states |= self.epsilon_closure(new_st)
                            states_from_st |= epsilon_reacheable_states
                            new_state |= states_from_st
                    if bool(new_state):
                        new_d[states, t] = frozenset(new_state)
                        new_K.add(frozenset(new_state))
                        if not new_state in checked:
                            to_check.add(frozenset(new_state))
                        if self.F != self.F.difference(new_state):
                            new_F.add(frozenset(new_state))
                checked.add(states)
            to_check.remove(states)
        for state in new_K.copy():
            for t in self.S - {EPSILON}:
                if not (state, t) in new_d:
                    if not SYNK in new_K:
                        self.add_synk(new_K, new_d, self.S - {EPSILON})
                    new_d[state, t] = SYNK
        return DFA(self.S - {EPSILON}, new_K, frozenset(new_q0), new_d, new_F)

    def remap_states[OTHER_STATE](self, f: 'Callable[[STATE], OTHER_STATE]') -> 'NFA[OTHER_STATE]':
        new_q0 = f(self.q0)
        new_K = set(map(f, self.K))
        new_d = {(f(k), t): set(map(f, v)) for (k, t), v in self.d.items()}
        new_F = set(map(f, self.F))
        return NFA(self.S, new_K, new_q0, new_d, new_F)
            

    def add_synk(self, new_K: set, new_d: dict, S: set):
        new_K.add(SYNK)
        for t in S:
            new_d[SYNK, t] = SYNK
