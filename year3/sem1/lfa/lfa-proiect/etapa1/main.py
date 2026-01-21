from src.DFA import DFA
from src.NFA import NFA

def frozenset_to_string(fset):
    result = ""

    # Helper function to recursively process frozensets
    def process_frozenset(current_fset):
        nonlocal result  # Allow access to the result variable
        for element in current_fset:
            if isinstance(element, frozenset):  # Check if the element is a frozenset
                process_frozenset(element)  # Recur for inner frozenset
            else:
                result += str(element)  # Concatenate non-frozenset elements to result

    process_frozenset(fset)  # Start the recursion
    return result

# nfa = NFA(
#             {'a', 'b'},
#             {0, 1, 2, 3},
#             0,
#             {
#                 (0, 'a'): {1},
#                 (0, ''): {2},
#                 (1, 'b'): {1},
#                 (1, 'a'): {2},
#                 (1, ''): {3},
#                 (2, ''): {3},
#                 (3, ''): {1},
#                 (3, 'a'): {2}
#             },
#             {2},
#         )

# print(nfa)
# print()
# print(nfa.subset_construction())
# print()
# print(nfa.subset_construction().accept("aaaabbaa"))
# print()
# print(nfa.remap_states(lambda x:"s" + str(x)))

nfa = NFA(
            {'a', 'b'},
            {0, 1, 2, 3},
            0,
            {
                (0, 'a'): {1},
                (0, ''): {2},
                (1, 'a'): {2},
                (1, 'b'): {1},
                (1, ''): {3},
                (2, 'b'): {3},
                (3, 'a'): {2},
                (3, ''): {1},
            },
            {2},
        )

print(nfa)
print()
print(nfa.subset_construction().remap_states(frozenset_to_string))
print()
print(nfa.subset_construction().minimize().remap_states(frozenset_to_string))
