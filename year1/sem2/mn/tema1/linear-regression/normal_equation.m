function [Theta] = normal_equation(FeaturesMatrix, Y, tol, iter)
  % get matrix size
  [m n] = size(FeaturesMatrix);
  % fill initial theta with zeros
  Theta = zeros(n + 1, 1);
  % get A and b from formula
  A = FeaturesMatrix' * FeaturesMatrix;
  b = FeaturesMatrix' * Y;
  val = eig(A);
  % verify if matrix is positive defined
  if all(val > 0)
    % perform operations to calculate Theta
    k = 1;
    r = b - A * Theta(2:n+1);
    v = r;
    tol_squared = tol * tol;
    while k < iter && r' * r > tol_squared
      t = (r' * r) / (v' * A * v);
      Theta(2:n+1) = Theta(2:n+1) + t * v;
      r_old = r;
      r = r - t * A * v;
      s = (r' * r) / (r_old' * r_old);
      v = r + s * v;
      k++;
    endwhile
  endif
endfunction

