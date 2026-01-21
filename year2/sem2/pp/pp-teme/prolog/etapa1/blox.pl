:- dynamic detailed_mode_disabled/0.
:- dynamic debug_moves/0.
:- ensure_loaded('files.pl').


% empty_state/1
% empty_state(-SNew)
% Construiește o stare goală (fără nicio informație), care va fi dată
% primului apel set/4
% [Block, Initial_pos, Target, [Tiles], [Fragile]]
empty_state([_, _, _, [], []]).

% coordonata (0, 0) este coltul din stanga/sus (chiar dacă nu există un
% tile acolo)

% set_tile/3
% set_tile(+S, +Pos, -SNew)
% Construiește starea SNew, care conține aceleași informații ca și S
% și în plus faptul că la poziția Pos se află o pătrățică normală.
set_tile([B, I, T, Tiles, Fragile], Pos, [B, I, T, [Pos|Tiles], Fragile]).

% set_blank/3
% set_blank(+S, +Pos, -SNew)
% Construiește starea SNew, care conține aceleași informații ca și S.
% Va fi apelat de tester doar pentru pozițiile fără pătrățele de la
% coordonate unde pentru același x și y mai mare, sau pentru același y
% și x mai mare, există pătrățele. Puteți să nu faceți nimic în acest
% predicat - depinde de cum vă reprezentați intern starea.
set_blank(S, _, S).

% set_target/3
% set_target(+S, +Pos, -SNew)
% Construiește starea SNew, care conține aceleași informații ca și S
% și în plus faptul că la poziția Pos se află gaura (scopul).
set_target([B, I, _, Tiles, Fragile], T, [B, I, T, Tiles, Fragile]).

% set_fragile/3
% set_fragile(+S, +Pos, -SNew)
% Construiește starea SNew, care conține aceleași informații ca și S
% și în plus faptul că la poziția Pos se o pătrățică fragilă, pe care
% blocul nu poate sta în picioare.
set_fragile([B, I, T, Tiles, Fragile], Pos, [B, I, T, Tiles, [Pos|Fragile]]).

% set_block_initial/3
% set_block_initial(+S, +Pos, -SNew)
% Construiește starea SNew, care conține aceleași informații ca și S
% și în plus faptul că la poziția Pos se află inițial blocul, plasat în
% picioare.
set_block_initial([_, _, T, Tiles, Fragile], Pos, [Pos, Pos, T, Tiles, Fragile]).


% get_b_pos/2
% get_b_pos(+S, -BlockPos)
% Obtine pozitia sau pozitiile blocului (în funcție de dacă blocul este
% în picioare sau culcat, ca (X, Y) sau ca [(X1, Y1), (X2, Y2)]
get_b_pos([B, _, _, _, _], B).

% get_bounds/5
% get_bounds(+S, -Xmin, -Xmax, -Ymin, -Ymax).
% Obtine coordonatele limită de pe hartă la care exită celule.
get_bounds([_, (Xinitial, Yinitial), _, Tiles, [X|Rest]], Xmin, Xmax, Ymin, Ymax) :-
	get_bounds([_, (Xinitial, Yinitial), _, [X|Tiles], Rest], Xmin, Xmax, Ymin, Ymax).
get_bounds([_, (X, Y), _, [], []], X, X, Y, Y).
get_bounds([_, (Xinitial, Yinitial), _, [(X, Y)|Rest], []], Xmin, Xmax, Ymin, Ymax) :-
    get_bounds([_, (Xinitial, Yinitial), _, Rest, []], Xmin1, Xmax1, Ymin1, Ymax1), min(X, Xmin1, Xmin), min(Y, Ymin1, Ymin),
    max(X, Xmax1, Xmax), max(Y, Ymax1, Ymax).

min(X, Y, Min) :- X =< Y -> Min = X ; Min = Y.
max(X, Y, Max) :- X >= Y -> Max = X; Max = Y.

% get_cell/3
% get_cell(S, Pos, Type).
% Leagă Type la tipul pătrățelei de la poziția Pos. Type trebuie legat
% la:
% tile - pentru o pătrățică obișnuită.
% fragile - pentru o pătrățică fragilă.
% target - pentru scop (gaura).
% oswitch - pentru switch de tip o.
% xswitch - pentru switch de tip x.
%
% Dacă la poziția respectivă nu se află nimic, sau este în afara
% limitelor date de get_bounds, predicatul întoarce false.
get_cell([_, _, (Xtarget, Ytarget), _, _], (X, Y), target) :- Xtarget == X, Ytarget == Y.
get_cell([_, (Xtarget, Ytarget), _, _, _], (X, Y), tile) :- Xtarget == X, Ytarget == Y.
get_cell([_, _, _, [], []], _, _) :- false.
get_cell([_, _, _, [(X, Y)|_], _], (X, Y), tile).
get_cell([_, _, _, _, [(X, Y)|_]], (X, Y), fragile).
get_cell([_, _, T, [_|Rest], Fragile], (X, Y), Type) :- get_cell([_, _, T, Rest, Fragile], (X, Y), Type).
get_cell([_, _, T, [], [_|Rest]], (X, Y), Type) :- get_cell([_, _, T, [], Rest], (X, Y), Type).

% move/3
% move(S, Move, SNext)
% Calculează în SNext starea care rezultă din realizarea mutării Move în
% starea S.
% Mutarea este una dintre d, u, l, r.
% Întoarce false dacă mutarea duce la căderea blocului în vid (nu dacă
% blocul a ajuns la scop).
set_block([_, I, Target, Tiles, Fragile], B, [B, I, Target, Tiles, Fragile]).
move(S, Dir, SNext) :- get_b_pos(S, (X, Y)), neighbor((X, Y), Dir, P1), neighbor2((X, Y), Dir, P2),
	get_cell(S, P1, _), get_cell(S, P2, _), set_block(S, [P1, P2], SNext).
move(S, Dir, SNext) :- get_b_pos(S, [(X1, Y1), (X2, Y2)]), neighbor((X1, Y1), Dir, (X2, Y2)), neighbor((X2, Y2), Dir, P),
	get_cell(S, P, _), \+ get_cell(S, P, fragile), set_block(S, P, SNext).
move(S, Dir, SNext) :- get_b_pos(S, [(X1, Y1), (X2, Y2)]), neighbor((X2, Y2), Dir, (X1, Y1)), neighbor((X1, Y1), Dir, P),
	get_cell(S, P, _), \+ get_cell(S, P, fragile), set_block(S, P, SNext).
move(S, Dir, SNext) :- get_b_pos(S, [(X1, Y1), (X2, Y2)]), \+ neighbor((X1, Y1), Dir, (X2, Y2)), \+ neighbor((X2, Y2), Dir, (X1, Y1)),
	neighbor((X1, Y1), Dir, P1), neighbor((X2, Y2), Dir, P2), get_cell(S, P1, _), get_cell(S, P2, _), set_block(S, [P1, P2], SNext).

% is_final/1
% is_final(S)
% Întoarce adevărat dacă în starea S blocul este în picioare, pe aceeași
% poziție cu gaura (scopul).
is_final([(X, Y), _, (X, Y), _, _]).

% pentru etapa 2
% set_switch(+S, +Pos, +Switch, +Func, +Positions, SOut)
% Switch: o sau x
% Func: switch, uponly sau dnonly
% Position: pozitiile podului
set_switch(S, P, _, _, _, SNew) :- set_tile(S, P, SNew).
