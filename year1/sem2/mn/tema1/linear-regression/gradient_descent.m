function [Theta] = gradient_descent(FeatureMatrix, Y, n, m, alpha, iter)
  % initialize start Theta with zeros
  Theta = zeros(n + 1, 1);
  for l = 1:iter
    % calculate h(theta)
    h_theta = FeatureMatrix * Theta(2:end);
    % calulate deriv
    deriv = FeatureMatrix' * (h_theta - Y);
    deriv ./= m;
    % calculate Theta vector
    Theta(2:n+1) = Theta(2:n+1) - alpha * deriv;
  endfor
endfunction

