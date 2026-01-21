from .Regex import Regex, parse_regex
from .NFA import NFA
from .DFA import DFA
from functools import reduce

class Lexer:
    def __init__(self, spec: list[tuple[str, str]]) -> None:
        self.dfa_specs = [(k, parse_regex(r).thompson().subset_construction().minimize()) for (k, r) in spec]

    def lex(self, word: str) -> list[tuple[str, str]] | None:
        # this method splits the lexer into tokens based on the specification and the rules described in the lecture
        # the result is a list of tokens in the form (TOKEN_NAME:MATCHED_STRING)

        # if an error occurs and the lexing fails, you should return none
        final_list = []
        i = 0
        # (state, start_idx, end_idx)
        posibilites = [(None, 0, 0) for _ in self.dfa_specs]
        reset_from(i, posibilites, self.dfa_specs)
        max_len = 0
        max_len_idx = 0
        line = 0
        prev_lines_chrs = 0
        nex_line_idx_counted = set()
        while i < len(word):
            if word[i] == '\n' and i not in nex_line_idx_counted:
                nex_line_idx_counted.add(i)
                line += 1
                prev_lines_chrs = i + 1
            exist_posibilites = False
            for j in range(len(self.dfa_specs)):
                if posibilites[j][0] != False: # not in synk state
                    posibilites[j] = (self.dfa_specs[j][1].update(word[i]), posibilites[j][1], posibilites[j][2])
                    if posibilites[j][0] != False:
                        exist_posibilites = True
                    if posibilites[j][0] == True: # we are in final state
                        posibilites[j] = (posibilites[j][0], posibilites[j][1], i + 1)
                        if (posibilites[j][2] - posibilites[j][1] > max_len):
                            max_len = posibilites[j][2] - posibilites[j][1]
                            max_len_idx = j

            if not exist_posibilites or i == len(word) - 1:
                if max_len > 0:
                    final_list.append((self.dfa_specs[max_len_idx][0], word[posibilites[max_len_idx][1]:posibilites[max_len_idx][2]]))
                    i = posibilites[max_len_idx][2]
                    reset_from(i, posibilites, self.dfa_specs)
                    max_len = 0
                else:
                    if all_in_sync(posibilites):
                        return [("", f"No viable alternative at character {i - prev_lines_chrs}, line {line}")]
                    elif i == len(word) - 1:
                        return [("", f"No viable alternative at character EOF, line {line}")]
                    else:
                        return None
            else:
                i += 1
        return final_list


def reset_from(i: int, posibilites: list[tuple[None, int, int]], dfa_specs: list[tuple[str, DFA]]):
    for _, dfa in dfa_specs:
        dfa.reset()
    for j in range(len(posibilites)):
        posibilites[j] = (None, i, i)

def all_in_sync(posibilites: list[tuple[None, int, int]]):
    for state, _, _ in posibilites:
        if state != False:
            return False
    return True
