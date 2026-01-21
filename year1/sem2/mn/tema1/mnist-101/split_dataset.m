function [X_train, y_train, X_test, y_test] = split_dataset(X, y, percent)
  % concatenate matrix and vector
  M = [X, y];
  % get matrix size
  [m n] = size(X);
  % shuffle lines of concatenated matrix
  random_M = M(randperm(size(M, 1)), :);
  % calculate number of lines for training
  train = (m * percent);
  % set X_train, X_test, y_train, y_test
  X_train = random_M(1:train, 1:n);
  X_test = random_M(train+1:m, 1:n);
  y_train = random_M(1:train, n+1);
  y_test = random_M(train+1:m, n+1);
endfunction

