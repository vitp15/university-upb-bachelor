function [Error] = ridge_regression_cost_function(Theta, Y, FeatureMatrix, lambda)
  Error = 0;
  % get matrix size
  [m n] = size(FeatureMatrix);
  termen = 0;
  % calculate sum of Theta elements in square
  for j = 1:n
    termen += (Theta(j) * Theta(j));
  endfor
  for i = 1:m
    h_theta = 0;
    % calculate h(theta)
    for j = 1:n
      h_theta += Theta(j + 1) * FeatureMatrix(i, j);
    endfor
    % calculate error
    Error += ((h_theta - Y(i)) * (h_theta - Y(i)));
  endfor
  Error /= 2 * m;
  Error += lambda * termen;
endfunction

