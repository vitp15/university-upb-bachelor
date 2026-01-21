function [Y, InitialMatrix] = parse_data_set_file(file_path)
  % get all data from file
  data = fileread(file_path);
  % split data by space or newline
  data = regexp(data, '[\n ]+', 'split');
  % get matrix size
  m = str2num(data{1, 1});
  n = str2num(data{1, 2});
  data = data(3:end);

  % reshape vector in matrix
  C = cell(m, n + 1);
  C = reshape(data, n+1, m)';

  % get Y vector
  for i = 1:m
      Y(i, 1) = str2num(C{i, 1});
  endfor

  % get InitialMatrix
  InitialMatrix = C(1:m, 2:n+1);
endfunction

