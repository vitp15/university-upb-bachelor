function [G, c] = get_Jacobi_parameters(Link)
  % get matrix size
  [m n] = size(Link);
  % get G and c from Link Matrix
  G = Link(1:m-2, 1:n-2);
  c = Link(1:m-2, n-1);
endfunction

