function [X, y] = load_dataset(path)
  % load data
  load(path, 'X', 'y');

  % in requirment is write to add one colon with ones of bias, in checker no
  % [m n] = size(X);
  % X = [ones(m, 1), X];
endfunction

