function [x, err, steps] = perform_iterative(G, c, x0, tol, max_steps)
  [n n] = size(G);
  G = speye(n) - G;
  % fill x with zerops
  x = zeros(n,1);
  for steps = 1:max_steps
    % calculate x
    x = x0 - G * x0 + c ./ diag(G);
    err = norm(x - x0);
    % if err is less than tol stop
    if err < tol
      break;
    endif
    x0 = x;
  endfor
endfunction

