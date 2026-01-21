function [Link] = get_link_matrix(Labyrinth)
  [m n] = size(Labyrinth);
  % create sparce matrix
  Link = spalloc(m * n + 2, m * n + 2);
  for i = 1:m
    for j = 1:n
      % get bytes from number
      bytes = dec2bin(Labyrinth(i, j), 4);
      zero_nrs = 0;
      % get numer of zeros from bytes vector (number of aviable directions)
      for k = 1:4
        if bytes(k) == '0'
          zero_nrs++;
        endif
      endfor
      % if wall doesnt exist make corect links and write them in our mtrix
      if bytes(1) == '0'
        if i == 1
          Link(n * (i - 1) + j, m * n + 1) = 1 / zero_nrs;
        else
          Link(n * (i - 1) + j, n * (i - 2) + j) = 1 / zero_nrs;
        endif
      endif
      if bytes(2) == '0'
        if i == m
          Link(n * (i - 1) + j, m * n + 1) = 1 / zero_nrs;
        else
          Link(n * (i - 1) + j, n * i + j) = 1 / zero_nrs;
        endif
      endif
      if bytes(3) == '0'
        if j == n
          Link(n * (i - 1) + j, m * n + 2) = 1 / zero_nrs;
        else
          Link(n * (i - 1) + j, n * (i - 1) + j + 1) = 1 / zero_nrs;
        endif
      endif
      if bytes(4) == '0'
        if j == 1
          Link(n * (i - 1) + j, m * n + 2) = 1 / zero_nrs;
        else
          Link(n * (i - 1) + j, n * (i - 1) + j - 1) = 1 / zero_nrs;
        endif
      endif
    endfor
  endfor
  % make links from win to win and lose to lose (like in condition)
  Link(m * n + 1, m * n + 1) = 1;
  Link(m * n + 2, m * n + 2) = 1;
endfunction

