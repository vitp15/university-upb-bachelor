function [path] = heuristic_greedy(start_position, probabilities, Adj)
  [m n] = size(Adj);
  pos = 1;
  % set first position
  path(pos) = start_position;
  % create a vector where we will remember what cell we visited
  visited = zeros(n - 1, 1);
  visited(path(pos)) = 1;
  while !isempty(path)
    % if we are at win position finish search
    if (path(pos)) == n - 1
      break;
    endif
    max_prob = -inf;
    pos_of_max = 0;
    % search next position with maximum probability of win
    for i = 1:n-1
      if (Adj(path(pos), i) == 1
          && visited(i) == 0
          && probabilities(i) > max_prob)
        max_prob = probabilities(i);
        pos_of_max = i;
      endif
    endfor
    % if we dont have more where to go delete last positon
    if pos_of_max == 0
      path(pos) = [];
      pos--;
    % else if we fund this position go on them
    else
      visited(pos_of_max) = 1;
      pos++;
      path(pos) = pos_of_max;
    endif
  endwhile
endfunction

