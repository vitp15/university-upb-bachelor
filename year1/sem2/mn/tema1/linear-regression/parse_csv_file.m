function [Y, InitialMatrix] = parse_csv_file(file_path)
  % read data from csv file
  data = textread(file_path, '%s', 'delimiter', ',', 'headerlines', 1);
  n = 13;
  % calculate number of lines
  m = size(data)(1, 1) / n;
  C = cell(m, n);
  % create matrix of data
  for i = 1:m
    for j = 1:n
      C(i, j) = strsplit(data{(i - 1) * n + j}, '\t');
    endfor
  endfor
  % get Y vector
  for i = 1:m
    Y(i, 1) = str2num(C{i, 1});
  endfor
  % get InitialMatrix
  InitialMatrix = C(1:m, 2:n);
endfunction

