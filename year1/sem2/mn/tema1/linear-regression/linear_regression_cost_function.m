function [Error] = linear_regression_cost_function(Theta, Y, FeatureMatrix)
  % get matrix size
  [m n] = size(FeatureMatrix);
  Error = 0;
  for i = 1:m
    h_theta = 0;
    % calculate h(theta)
    for j = 1:n
      h_theta += Theta(j + 1) * FeatureMatrix(i, j);
    endfor
    % calculate error
    Error += (h_theta - Y(i)) * (h_theta - Y(i));
  endfor
  Error /= 2 * m;
endfunction

