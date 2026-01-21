from src.Lexer import Lexer
from src.Regex import parse_regex
from src.DFA import DFA
from src.NFA import NFA
from src.Parser import *

parser = Parser()
print(parser.parse("\\x.(x + 2)"))
