from .DFA import DFA
from .NFA import NFA
from .Regex import Regex, parse_regex
from .Lexer import Lexer
from dataclasses import dataclass

class Expresion:
    def __str__(self):
        return ""

@dataclass
class Var(Expresion):
    var: str

    def __str__(self):
        if self.var.isdigit():
            return f"Val {self.var}"
        else:
            return f"Var \"{self.var}\""

@dataclass 
class Parant(Expresion):
    left: Expresion
    right: Expresion
    op: str
    show: bool

    def __str__(self):
        if self.show:
            return f"Parant ({op_str(self.op)} ({str(self.left)}) ({str(self.right)}))"
        else:
            return f"{op_str(self.op)} ({str(self.left)}) ({str(self.right)})"
    
@dataclass 
class Lambda(Expresion):
    var: Var
    expr: Expresion

    def __str__(self):
        return f"Lambda ({str(self.var)}) -> {str(self.expr)}"

class Parser():
    def parse(self, input: str) -> str:
        new_input = refactor_input(input)
        spec = [("LEFT_PARANT", "\\("),
            ("RIGHT_PARANT", "\\)"),
            ("BACKSLASH", "\\\\"),
            ("DOT", "."),
            ("WHITESPACE", "\\ *"),
            ("PLUS", "\\+"),
            ("MINUS", "\\-"),
            ("MULT", "\\*"),
            ("DIV", "\\/"),
            ("VAR", "([a-z]*[A-Z]*[0-9]*)*")]
        lexer = Lexer(spec)
        result = [(k, v) for k, v in lexer.lex(new_input) if k != "WHITESPACE"] # removing whitespace from lexer result
        return str(parse_expresion(result, new_input == input)[0])

def parse_expresion(result: list[tuple[str, str]], show_parant: bool = True) -> tuple[Expresion, list[tuple[str, str]]]:
    if len(result) == 0:
        return Expresion()
    current_key, value = result[0]
    if current_key == "LEFT_PARANT":
        return parse_parant(result, show_parant)
    elif current_key == "BACKSLASH":
        return parse_lambda(result)
    elif current_key == "VAR":
        return Var(value), result[1:]
    else:
        raise SyntaxError()

def parse_lambda(result: list[tuple[str, str]]) -> tuple[Parant, list[tuple[str, str]]]:
    if len(result) == 0 or result[0][0] != "BACKSLASH":
        raise SyntaxError()
    var, result_var = parse_expresion(result[1:])
    if len(result_var) == 0 or result_var[0][0] != "DOT":
        raise SyntaxError()
    expr, result_expr = parse_expresion(result_var[1:])
    return Lambda(var, expr), result_expr

def parse_parant(result: list[tuple[str, str]], show_parant: bool = True) -> tuple[Lambda, list[tuple[str, str]]]:
    if len(result) == 0 or result[0][0] != "LEFT_PARANT":
        raise SyntaxError()
    left, result_left = parse_expresion(result[1:])
    if len(result_left) < 2:
        raise SyntaxError()
    op = result_left[0][1]
    right, result_right = parse_expresion(result_left[1:])
    if result_right[0][0] != "RIGHT_PARANT":
        raise SyntaxError()
    return Parant(left, right, op, show_parant), result_right[1:]

# condition from ocw are: '('<e> (' '|'+'|'-'|'/'|'*') <e>')' but in tests it is posible without first ( and )
# so if first ( and ) don't exist add it
def refactor_input(input: str) -> str:
    nr_op = 0
    nr_parant = 0
    for ch in input:
        if ch == '+' or ch == '-' or ch =='*' or ch == '/':
            nr_op += 1
        elif ch == '(':
            nr_parant += 1
    if nr_parant < nr_op:
        return f"({input})"
    else:
        return input
    
def op_str(op: str) -> str:
    if op == '+':
        return "Plus"
    elif op == '-':
        return "Minus"
    elif op == '*':
        return "Mult"
    elif op == '/':
        return "Div"
    else:
        return "Unknown operand"
