function [Labyrinth] = parse_labyrinth(file_path)
  % open file
  fid = fopen(file_path, 'r');
  % read matrix size
  m = fscanf(fid, '%d ', 1);
  n = fscanf(fid, '%d\n', 1);
  % read matrix data
  A = fscanf(fid, '%d ', [n m]);
  Labyrinth = A';
  % close file
  fclose(fid);
endfunction

