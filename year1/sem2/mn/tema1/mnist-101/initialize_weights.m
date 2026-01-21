function [matrix] = initialize_weights(L_prev, L_next)
  % calculate epsilon
  epsilon = sqrt(6) / sqrt(L_prev + L_next);
  % initialize matrix with random values from interval (-epsilon, epsilon)
  matrix = rand(L_next, L_prev+1) * (2 * epsilon) - epsilon;
endfunction

