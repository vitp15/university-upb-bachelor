from typing import Any, List, Tuple
from .NFA import NFA
from dataclasses import dataclass

EPSILON = ''

class Regex:
    def thompson(self) -> NFA[int]:
        raise NotImplementedError('the thompson method of the Regex class should never be called')

# you should extend this class with the type constructors of regular expressions and overwrite the 'thompson' method
# with the specific nfa patterns. for example, parse_regex('ab').thompson() should return something like:

# >(0) --a--> (1) -epsilon-> (2) --b--> ((3))

# extra hint: you can implement each subtype of regex as a @dataclass extending Regex
    

def parse_regex(regex: str) -> Regex:
    # create a Regex object by parsing the string

    # you can define additional classes and functions to help with the parsing process

    # the checker will call this function, then the thompson method of the generated object. the resulting NFA's
    # behaviour will be checked using your implementation form stage 1
    notVoid = False
    for chr in regex:
        if not chr in " ()":
            notVoid = True
            break
    if notVoid:
        return recursive_regex("(" + regex + ")")[0]
    return Void()

def recursive_regex(regex: str) -> Tuple[Regex, str]:
    currRegex: Regex

    while len(regex) > 0 and regex[0] in " *+?|": # *+?| can't be first in regex, if they are ignore it also ignore whitespace
        regex = regex[1:]
    if len(regex) == 0:
        return Void(), ""
    
    if regex[0] == '(':
        currRegex, regex = recursive_regex(regex[1:])
        currRegex, regex = check_for_special_char(currRegex, regex)
        while len(regex) != 0 and regex[0] != ')':
            firstChar = regex[0]
            nextRegex, regex = recursive_regex(regex)
            if firstChar == '|':
                currRegex = Union(currRegex, nextRegex)
            elif nextRegex != Epsilon():
                currRegex = Concat(currRegex, nextRegex)
        if regex[0] == ')':
            regex = regex[1:]
            currRegex, regex = check_for_special_char(currRegex, regex)
        return currRegex, regex
    else:
        if regex[0] ==')':
            return Epsilon(), regex
        currRegex, regex = get_curr_regex(regex)

    while len(regex) > 0 and regex[0] in " ": # ignore whitespace
        regex = regex[1:]
    if len(regex) == 0:
        return currRegex, ""
    
    if regex[0] == ')':
        return currRegex, regex
    
    currRegex, regex = check_for_special_char(currRegex, regex)
    if len(regex) == 0:
        return currRegex, ""
    
    if regex[0] == '|':
        return currRegex, regex
    elif regex[0] == '(':
        nextRegex, regex = recursive_regex(regex)
        if nextRegex == Epsilon():
            return currRegex, regex
        return Concat(currRegex, nextRegex), regex
    else:
        rightRegex, regex = recursive_regex(regex)
        if rightRegex == Epsilon():
            return currRegex, regex
        return Concat(currRegex, rightRegex), regex
    
def get_curr_regex(regex: str) -> Tuple[Regex, str]:
    if regex[0] == '\\':
        if len(regex) > 1:
            return Symbol(regex[1]), regex[2:]
        else:
            return Void(), regex[1:]
    elif regex[0] == '[':
        rregex, is_regex = try_sequence(regex)
        if is_regex:
            return rregex, regex[5:]
        else:
            if is_epsilon(regex):
                return Epsilon(), regex[3:]
            else:
                return Symbol(regex[0]), regex[1:]
    else:
        if is_epsilon(regex):
                return Epsilon(), regex[3:]
        else:
            return Symbol(regex[0]), regex[1:]
        
def check_for_special_char(currRegex: Regex, regex: str) -> Tuple[Regex, str]:
    while len(regex) > 0 and regex[0] in "*+?":
        if regex[0] == '*':
            currRegex = Star(currRegex)
        elif regex[0] == '+':
            currRegex = Concat(currRegex, Star(currRegex))
        elif regex[0] == '?':
            currRegex = Union(currRegex, Epsilon())
        regex = regex[1:]
    return currRegex, regex

def is_epsilon(regex: str) -> bool:
    return len(regex) >= 3 and regex[:3] == 'eps'

def try_sequence(regex: str) -> Tuple[Regex, bool]:
    if len(regex) >= 5:
        if regex[:5] == "[A-Z]":
            return bigLetters(''), True
        elif regex[:5] == "[a-z]":
            return smallLetters(''), True
        elif regex[:5] == "[0-9]":
            return numbers(''), True
    return Void(), False

def bigLetters(currLeter: str) -> Regex:
    if currLeter == '':
        return Union(Symbol('A'), bigLetters('B'))
    elif currLeter == 'Z':
        return Symbol('Z')
    return Union(Symbol(currLeter), bigLetters(chr(ord(currLeter) + 1)))

def smallLetters(currLeter: str) -> Regex:
    if currLeter == '':
        return Union(Symbol('a'), smallLetters('b'))
    elif currLeter == 'z':
        return Symbol('z')
    return Union(Symbol(currLeter), smallLetters(chr(ord(currLeter) + 1)))
                 
def numbers(currNumber: str) -> Regex:
    if currNumber == '':
        return Union(Symbol('0'), numbers('1'))
    elif currNumber == '9':
        return Symbol('9')
    return Union(Symbol(currNumber), numbers(str(int(currNumber) + 1)))

@dataclass
class Void(Regex):
    pass

    def __str__(self) -> str:
        return 'void'
    
    def thompson(self) -> NFA[int]:
        return NFA(set(), {0, 1}, 0, {}, {1})

@dataclass
class Epsilon(Regex):
    pass

    def __str__(self) -> str:
        return '[eps]'
    
    def thompson(self) -> NFA[int]:
        return NFA(set(), {0}, 0, {}, {0})

@dataclass
class Symbol(Regex):
    symbol: str

    def __str__(self) -> str:
        return f'{self.symbol}'
    
    def thompson(self) -> NFA[int]:
        return NFA({self.symbol}, {0, 1}, 0, {(0, self.symbol): {1}}, {1})

@dataclass
class Union(Regex):
    left: Regex
    right: Regex

    def __str__(self) -> str:
        return f'({self.left}|{self.right})'
    
    def thompson(self) -> NFA[int]:
        leftNFA = self.left.thompson().remap_states(lambda x: x + 2)
        rightNFA = self.right.thompson().remap_states(lambda x: x + 1 + max(leftNFA.K))
        newS = leftNFA.S | rightNFA.S | {EPSILON}
        newK = leftNFA.K | rightNFA.K | {0, 1}
        new_d = leftNFA.d.copy()
        new_d.update(rightNFA.d)
        new_d[0, EPSILON] = {leftNFA.q0, rightNFA.q0}
        new_d[leftNFA.F.pop(), EPSILON] = {1}
        new_d[rightNFA.F.pop(), EPSILON] = {1}
        return NFA(newS, newK, 0, new_d, {1})
    
@dataclass
class Concat(Regex):
    left: Regex
    right: Regex

    def __str__(self) -> str:
        return f'{self.left}.{self.right}'
    
    def thompson(self) -> NFA[int]:
        leftNFA = self.left.thompson()
        rightNFA = self.right.thompson().remap_states(lambda x: x + 1 + max(leftNFA.K))
        newS = leftNFA.S | rightNFA.S | {EPSILON}
        newK = leftNFA.K | rightNFA.K
        new_d = leftNFA.d.copy()
        new_d.update(rightNFA.d)
        new_d[leftNFA.F.pop(), EPSILON] = {rightNFA.q0}
        return NFA(newS, newK, leftNFA.q0, new_d, rightNFA.F)

    
@dataclass
class Star(Regex):
    element: Regex

    def __str__(self) -> str:
        return f'({self.element})*'
    
    def thompson(self) -> NFA[int]:
        elementNFA = self.element.thompson().remap_states(lambda x: x + 2)
        newS = elementNFA.S | {EPSILON}
        newK = elementNFA.K | {0, 1}
        new_d = elementNFA.d.copy()
        new_d[0, EPSILON] = {elementNFA.q0, 1}
        new_d[elementNFA.F.pop(), EPSILON] = {elementNFA.q0, 1}
        return NFA(newS, newK, 0, new_d, {1})
