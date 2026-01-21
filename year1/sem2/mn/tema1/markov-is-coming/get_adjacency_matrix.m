function [Adj] = get_adjacency_matrix(Labyrinth)
  [m n] = size(Labyrinth);
  % create sparce matrix
  Adj = spalloc(m * n + 2, m * n + 2);
  for i = 1:m
    for j = 1:n
      % get bytes from number
      bytes = dec2bin(Labyrinth(i, j), 4);
      % if wall doesnt exist make corect links and write them in our mtrix
      if bytes(1) == '0'
        if i == 1
          Adj(n * (i - 1) + j, m * n + 1) = 1;
        else
          Adj(n * (i - 1) + j, n * (i - 2) + j) = 1;
        endif
      endif
      if bytes(2) == '0'
        if i == m
          Adj(n * (i - 1) + j, m * n + 1) = 1;
        else
          Adj(n * (i - 1) + j, n * i + j) = 1;
        endif
      endif
      if bytes(3) == '0'
        if j == n
          Adj(n * (i - 1) + j, m * n + 2) = 1;
        else
          Adj(n * (i - 1) + j, n * (i - 1) + j + 1) = 1;
        endif
      endif
      if bytes(4) == '0'
        if j == 1
          Adj(n * (i - 1) + j, m * n + 2) = 1;
        else
          Adj(n * (i - 1) + j, n * (i - 1) + j - 1) = 1;
        endif
      endif
    endfor
  endfor
  % make links from win to win and lose to lose (like in condition)
  Adj(m * n + 1, m * n + 1) = 1;
  Adj(m * n + 2, m * n + 2) = 1;
endfunction

