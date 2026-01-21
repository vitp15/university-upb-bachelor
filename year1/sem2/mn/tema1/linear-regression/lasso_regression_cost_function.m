function [Error] = lasso_regression_cost_function(Theta, Y, FeatureMatrix, lambda)
  Error = 0;
  % get matrix size
  [m n] = size(FeatureMatrix);
  for i = 1:m
    h_theta = 0;
    % calculate h(theta)
    for j = 1:n
      h_theta += Theta(j + 1) * FeatureMatrix(i, j);
    endfor
    % calculate error
    Error += ((Y(i) - h_theta) * (Y(i) - h_theta) + lambda * norm(Theta, 1));
  endfor
  Error /= m;
endfunction

